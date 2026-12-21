/*
 * Copyright (c) 2024 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: MIT
 */

/** @file
 *  @brief Channel Sounding initiator with UART ranging output.
 */

#include <stdio.h>
#include <zephyr/bluetooth/cs.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/reboot.h>

#if !defined(CONFIG_MARS_CS_INLINE_PCT)
#include <bluetooth/services/ras.h>
#endif

#include "addr_utils.h"
#include "antenna.h"
#include "ble_callbacks.h"
#include "cs_initiator.h"
#include "cs_watchdog.h"
#include "serialize.h"
#include "subevent.h"

LOG_MODULE_REGISTER(app_main, LOG_LEVEL_INF);

/** @brief Return the firmware CS settings and procedure interval. */
static struct cs_initiator_config get_initiator_config(void)
{
    const struct bt_le_cs_create_config_params create_config = {
        .id                     = 0,
        .mode                   = BT_CONN_LE_CS_MAIN_MODE_2_NO_SUB_MODE,
        .min_main_mode_steps    = 2,
        .max_main_mode_steps    = 5,
        .main_mode_repetition   = 0,
        .mode_0_steps           = 3,
        .role                   = BT_CONN_LE_CS_ROLE_INITIATOR,
        .rtt_type               = BT_CONN_LE_CS_RTT_TYPE_AA_ONLY,
        .cs_sync_phy            = BT_CONN_LE_CS_SYNC_1M_PHY,
        .channel_map_repetition = 1,
        .channel_selection_type = BT_CONN_LE_CS_CHSEL_TYPE_3B,
        .ch3c_shape             = BT_CONN_LE_CS_CH3C_SHAPE_HAT,
        .ch3c_jump              = 2,
#if IS_ENABLED(CONFIG_MARS_CS_INLINE_PCT)
        /* Bit 0 enables inline PCT transfer. */
        .cs_enhancements_1 = 1,
#endif
    };

    const struct cs_initiator_config config = {
        .create_config = create_config,
        .procedure_phy = BT_LE_CS_PROCEDURE_PHY_2M,
        /* ~5.33 Hz at a 37.5 ms connection interval, with UART headroom for
         * 75 Mode-0/2 steps at 921600 baud. Revisit if these settings change. */
        .min_procedure_interval = 5,
        .max_procedure_interval = 5,
    };

    return config;
}

/* Serialization uses the role from the negotiated configuration. */
static struct bt_conn_le_cs_config cs_config;

#if IS_ENABLED(CONFIG_MARS_CS_INLINE_PCT)
/** @brief Serialize completed subevents on the main thread to keep Bluetooth reception responsive. */
static void process_subevent_cb(SubeventResultEvent_t * p_local_event, SubeventResultEvent_t * p_peer_event)
{
    /* Feed the watchdog as completed procedures reach the UART consumer. */
    cs_watchdog_pet();

    serialize_run(p_local_event, p_peer_event);
}
#else
/** @brief Validate and serialize peer ranging data, then release the local step buffer. */
static void ranging_data_cb(struct bt_conn * p_conn, uint16_t ranging_counter, int err)
{
    ARG_UNUSED(p_conn);

    if (err)
    {
        LOG_ERR("Error when receiving ranging data with ranging counter %d (err %d)", ranging_counter, err);

        char msg[64];

        snprintf(msg, sizeof(msg), "RD error: counter %u, err %d", ranging_counter, err);
        (void)serialize_send_log_message(msg);

        /* Release the local step buffer after errors so later procedures can be received. */
        net_buf_simple_reset(cs_initiator_get_local_steps());

        if (!(cs_initiator_get_ras_feature_bits() & RAS_FEAT_REALTIME_RD))
        {
            net_buf_simple_reset(cs_initiator_get_peer_steps());
        }

        cs_initiator_give_sem_local_steps();
        return;
    }

    int32_t local_ranging_counter = cs_initiator_get_local_ranging_counter();

    if (ranging_counter != local_ranging_counter)
    {
        LOG_INF(
            "Ranging data dropped as peer ranging counter doesn't match local ranging "
            "data counter. (peer: %u, local: %u)",
            ranging_counter,
            local_ranging_counter);

        char msg[64];

        snprintf(msg, sizeof(msg), "RD dropped: peer %u, local %u", ranging_counter, local_ranging_counter);
        (void)serialize_send_log_message(msg);

        net_buf_simple_reset(cs_initiator_get_local_steps());

        if (!(cs_initiator_get_ras_feature_bits() & RAS_FEAT_REALTIME_RD))
        {
            net_buf_simple_reset(cs_initiator_get_peer_steps());
        }

        cs_initiator_give_sem_local_steps();
        return;
    }

    LOG_DBG("Ranging data received for ranging counter %d", ranging_counter);

    struct net_buf_simple * latest_local_steps = cs_initiator_get_local_steps();

    if (latest_local_steps->len == 0)
    {
        LOG_WRN("All subevents in ranging counter %u were aborted", local_ranging_counter);

        char msg[64];

        snprintf(msg, sizeof(msg), "All subevents aborted: counter %u", local_ranging_counter);
        (void)serialize_send_log_message(msg);

        net_buf_simple_reset(latest_local_steps);
        cs_initiator_give_sem_local_steps();

        if (!(cs_initiator_get_ras_feature_bits() & RAS_FEAT_REALTIME_RD))
        {
            net_buf_simple_reset(cs_initiator_get_peer_steps());
        }
        return;
    }

    /* Empty or failed procedures must not keep the watchdog alive. */
    cs_watchdog_pet();

    static SubeventResultEvent_t local_event;
    static SubeventResultEvent_t peer_event;

    size_t                           subevent_count;
    const struct cs_local_subevent * p_subevents = cs_initiator_get_subevents(&subevent_count);
    if (!subevent_populate(&local_event,
                           &peer_event,
                           cs_initiator_get_local_mac(),
                           cs_initiator_get_peer_mac(),
                           p_subevents,
                           subevent_count,
                           latest_local_steps,
                           cs_initiator_get_peer_steps(),
                           cs_config.role,
                           serialize_run))
    {
        LOG_ERR("Could not decode all subevents for ranging counter %u", ranging_counter);
    }

    net_buf_simple_reset(latest_local_steps);

    if (!(cs_initiator_get_ras_feature_bits() & RAS_FEAT_REALTIME_RD))
    {
        net_buf_simple_reset(cs_initiator_get_peer_steps());
    }

    cs_initiator_give_sem_local_steps();
    cs_initiator_give_sem_data_ready();
}

/** @brief Request available peer ranging data when its counter matches the local procedure. */
static void ranging_data_ready_cb(struct bt_conn * p_conn, uint16_t ranging_counter)
{
    LOG_DBG("Ranging data ready %i", ranging_counter);

    if (ranging_counter == cs_initiator_get_local_ranging_counter())
    {
        int err = bt_ras_rreq_cp_get_ranging_data(cs_initiator_get_connection(),
                                                  cs_initiator_get_peer_steps(),
                                                  ranging_counter,
                                                  ranging_data_cb);
        if (err)
        {
            LOG_ERR("Get ranging data failed (err %d)", err);
            net_buf_simple_reset(cs_initiator_get_local_steps());
            net_buf_simple_reset(cs_initiator_get_peer_steps());
            cs_initiator_give_sem_local_steps();
        }
    }
}
#endif

/** @brief Save the negotiated CS configuration for serialization. */
static void config_create_hook(struct bt_conn_le_cs_config * config)
{
    cs_config = *config;
}

/** @brief Reboot if watchdog recovery has not completed before the timer expires. */
static void reboot_fallback_handler(struct k_timer * timer)
{
    ARG_UNUSED(timer);

    sys_reboot(SYS_REBOOT_COLD);
}

static K_TIMER_DEFINE(reboot_fallback, reboot_fallback_handler, NULL);

/** @brief Recover stalled ranging by disconnecting, with a timed reboot fallback. */
static void cs_watchdog_recovery_cb(void)
{
    /* Start the reboot timer before UART output or disconnect can block. */
    k_timer_start(&reboot_fallback, K_MSEC(2000), K_NO_WAIT);

    (void)serialize_send_log_message("CS watchdog: no completed procedure, forcing disconnect");

    struct bt_conn * conn = ble_callbacks_get_connection();

    if (conn != NULL && bt_conn_disconnect(conn, BT_HCI_ERR_LOCALHOST_TERM_CONN) == 0)
    {
        return;
    }

    sys_reboot(SYS_REBOOT_COLD);
}

#define RF_SWITCH_SUPPLY_GPIO_NODE DT_NODELABEL(gpio2)
#define RF_SWITCH_SUPPLY_GPIO_PIN  5

/** @brief Initialize the initiator and process ranging data until shutdown. */
int main(void)
{
    int err;

    const struct device * rf_switch_supply_gpio = DEVICE_DT_GET(RF_SWITCH_SUPPLY_GPIO_NODE);
    if (!device_is_ready(rf_switch_supply_gpio))
    {
        LOG_ERR("RF switch supply is not ready");
        return 0;
    }

    err = gpio_pin_configure(rf_switch_supply_gpio, RF_SWITCH_SUPPLY_GPIO_PIN, GPIO_OUTPUT_HIGH);
    if (err)
    {
        LOG_ERR("Failed to configure RF switch supply P2.%02d high (err %d)", RF_SWITCH_SUPPLY_GPIO_PIN, err);
        return 0;
    }

    LOG_INF("Starting Mars Channel Sounding Initiator");

    err = bt_enable(NULL);
    if (err)
    {
        LOG_ERR("Bluetooth init failed (err %d)", err);
        return 0;
    }

    /* The watchdog starts on the first completed procedure, leaving setup time unrestricted. */
    cs_watchdog_init(cs_watchdog_recovery_cb);

#if IS_ENABLED(CONFIG_MARS_CS_INLINE_PCT)
    cs_initiator_set_process_subevent_cb(process_subevent_cb);
#else
    cs_initiator_set_ranging_data_cb(ranging_data_cb);
    cs_initiator_set_ranging_data_ready_cb(ranging_data_ready_cb);
#endif
    cs_initiator_set_config_created_cb(config_create_hook);

    const struct cs_initiator_config config = get_initiator_config();

    err = cs_initiator_start(&config);
    if (err)
    {
        LOG_ERR("CS initiator start failed (err %d); rebooting", err);

        k_sleep(K_SECONDS(1));
        sys_reboot(SYS_REBOOT_COLD);
        return 0;
    }

    while (true)
    {
#if IS_ENABLED(CONFIG_MARS_CS_INLINE_PCT)

        cs_initiator_consume_pending_event();
#else
        cs_initiator_take_sem_data_ready();
#endif
    }

    return 0;
}
