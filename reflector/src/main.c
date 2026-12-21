/*
 * Copyright (c) 2024 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: MIT
 */

/** @file
 *  @brief Channel Sounding Reflector with Ranging Responder sample
 */

#if !defined(CONFIG_MARS_CS_INLINE_PCT)
#include <bluetooth/services/ras.h>
#endif  // !defined(CONFIG_MARS_CS_INLINE_PCT)
#include <dk_buttons_and_leds.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/cs.h>
#include <zephyr/bluetooth/uuid.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/settings/settings.h>
#include <zephyr/sys/reboot.h>

#include "antenna.h"
#include "cs_diagnostics.h"
#include "cs_recovery.h"
#include "cs_watchdog.h"

LOG_MODULE_REGISTER(app_main, LOG_LEVEL_INF);

/** @brief LED used to indicate an active BLE connection. */
#define CON_STATUS_LED DK_LED1

/** @brief Semaphore signaled when a BLE connection is established. */
static K_SEM_DEFINE(sem_connected, 0, 1);
/** @brief Semaphore signaled when CS config creation completes. */
static K_SEM_DEFINE(sem_config, 0, 1);

/** @brief Current BLE connection reference. */
static struct bt_conn * gp_connection;

/** @brief BLE advertising data — flags, device name, and (in RAS mode) Ranging Service UUID. */
#if IS_ENABLED(CONFIG_MARS_CS_INLINE_PCT)
static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
    BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME, sizeof(CONFIG_BT_DEVICE_NAME) - 1),
};
#else   // IS_ENABLED(CONFIG_MARS_CS_INLINE_PCT)
static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, (BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)),
    BT_DATA_BYTES(BT_DATA_UUID16_ALL, BT_UUID_16_ENCODE(BT_UUID_RANGING_SERVICE_VAL)),
    BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME, sizeof(CONFIG_BT_DEVICE_NAME) - 1),
};
#endif  // IS_ENABLED(CONFIG_MARS_CS_INLINE_PCT)

/** @brief Callback for BLE connection established — stores connection ref and lights LED. */
static void connected_cb(struct bt_conn * conn, uint8_t err)
{
    char addr[BT_ADDR_LE_STR_LEN];

    (void)bt_addr_le_to_str(bt_conn_get_dst(conn), addr, sizeof(addr));
    LOG_INF("Connected to %s (err 0x%02X)", addr, err);

    if (err)
    {
        bt_conn_unref(conn);
        gp_connection = NULL;
    }
    else
    {
        gp_connection = bt_conn_ref(conn);

        k_sem_give(&sem_connected);

        dk_set_led_on(CON_STATUS_LED);
    }
}

/** @brief Callback for BLE disconnection — reboots the device. */
static void disconnected_cb(struct bt_conn * conn, uint8_t reason)
{
    LOG_INF("Disconnected (reason 0x%02X)", reason);

    bt_conn_unref(conn);
    gp_connection = NULL;

    dk_set_led_off(CON_STATUS_LED);

    sys_reboot(SYS_REBOOT_COLD);
}

/** @brief Callback for CS remote capabilities exchange completion. */
static void remote_capabilities_cb(struct bt_conn * conn, uint8_t status, struct bt_conn_le_cs_capabilities * params)
{
    ARG_UNUSED(conn);

    if (status == BT_HCI_ERR_SUCCESS)
    {
        antenna_set_peer_count(params->num_antennas_supported);
        LOG_INF("CS capability exchange completed. (peer antennas: %u)", params->num_antennas_supported);
    }
    else
    {
        LOG_WRN("CS capability exchange failed. (HCI status 0x%02x)", status);
    }
}

/** @brief Callback for CS config creation — logs config details and signals semaphore. */
static void config_create_cb(struct bt_conn * conn, uint8_t status, struct bt_conn_le_cs_config * config)
{
    ARG_UNUSED(conn);

    if (status == BT_HCI_ERR_SUCCESS)
    {
        cs_log_config(config);

        k_sem_give(&sem_config);
    }
    else
    {
        LOG_WRN("CS config creation failed. (HCI status 0x%02x)", status);
    }
}

/** @brief Callback for CS security enable completion. */
static void security_enable_cb(struct bt_conn * conn, uint8_t status)
{
    ARG_UNUSED(conn);

    if (status == BT_HCI_ERR_SUCCESS)
    {
        LOG_INF("CS security enabled.");
    }
    else
    {
        LOG_WRN("CS security enable failed. (HCI status 0x%02x)", status);
    }
}

/** @brief Callback for CS procedure enable completion — logs procedure parameters. */
static void procedure_enable_cb(struct bt_conn *                                 conn,
                                uint8_t                                          status,
                                struct bt_conn_le_cs_procedure_enable_complete * params)
{
    ARG_UNUSED(conn);

    cs_log_procedure(status, params);
}

BT_CONN_CB_DEFINE(conn_cb) = {
    .connected                               = connected_cb,
    .disconnected                            = disconnected_cb,
    .le_cs_read_remote_capabilities_complete = remote_capabilities_cb,
    .le_cs_config_complete                   = config_create_cb,
    .le_cs_security_enable_complete          = security_enable_cb,
    .le_cs_procedure_enable_complete         = procedure_enable_cb,
};

/**
 * @brief CS liveness watchdog pet source (#116).
 *
 * Pets only on subevents that COMPLETED with step data — the mirror of the
 * initiator's step accumulation (aborted subevents are discarded there). The
 * RRSP's RD-ready notify is NOT a liveness signal: it fires on procedures
 * whose subevents all aborted, which is exactly the storm signature.
 */
static void cs_watchdog_subevent_cb(struct bt_conn * conn, struct bt_conn_le_cs_subevent_result * result)
{
    ARG_UNUSED(conn);

    if (result->header.subevent_done_status == BT_CONN_LE_CS_SUBEVENT_ABORTED)
    {
        /* Desk observability for the #116 root-cause follow-up: the LL abort
         * reasons (NO_CS_SYNC vs SCHED_CONFLICT) are invisible on the rig. */
        LOG_WRN(
            "CS subevent aborted: proc=%u sub_abort_reason=%u proc_abort_reason=%u "
            "nsteps=%u abort_step=%u",
            result->header.procedure_counter,
            result->header.subevent_abort_reason,
            result->header.procedure_abort_reason,
            result->header.num_steps_reported,
            result->header.abort_step);
        return;
    }

    if (result->header.subevent_done_status == BT_CONN_LE_CS_SUBEVENT_COMPLETE && result->header.num_steps_reported > 0)
    {
        cs_watchdog_pet();
    }
}

BT_CONN_CB_DEFINE(cs_watchdog_conn_cb) = {
    .le_cs_subevent_data_available = cs_watchdog_subevent_cb,
};

/**
 * @brief Recover stalled ranging on a dedicated worker thread.
 *
 * Disconnect to trigger a reboot. Arm a 2 s fallback first so a blocked
 * disconnect cannot prevent a reboot.
 */
static void cs_watchdog_recovery_cb(void)
{
    cs_recovery_arm_fallback();
    cs_recovery_disconnect_or_reboot(gp_connection);
}

int main(void)
{
    int err;

    LOG_INF("Starting Mars Channel Sounding Reflector");

    dk_leds_init();

    err = bt_enable(NULL);
    if (err)
    {
        LOG_ERR("Bluetooth init failed (err %d)", err);
        return 0;
    }

    /* CS liveness watchdog (#116): inert until the first completed subevent
     * with step data pets it, so the handshake never false-triggers it. */
    cs_watchdog_init(cs_watchdog_recovery_cb);

    if (IS_ENABLED(CONFIG_BT_SETTINGS))
    {
        settings_load();
    }

    err = bt_le_adv_start(BT_LE_ADV_CONN_FAST_2, ad, ARRAY_SIZE(ad), NULL, 0);
    if (err)
    {
        LOG_ERR("Advertising failed to start (err %d)", err);
        return 0;
    }

    while (true)
    {
        k_sem_take(&sem_connected, K_FOREVER);

        const struct bt_le_cs_set_default_settings_param default_settings = {
            .enable_initiator_role     = false,
            .enable_reflector_role     = true,
            .cs_sync_antenna_selection = BT_LE_CS_ANTENNA_SELECTION_OPT_REPETITIVE,
            .max_tx_power              = BT_HCI_OP_LE_CS_MAX_MAX_TX_POWER,
        };

        err = bt_le_cs_set_default_settings(gp_connection, &default_settings);
        if (err)
        {
            LOG_ERR("Failed to configure default CS settings (err %d)", err);
            return 0;
        }

#if IS_ENABLED(CONFIG_MARS_CS_INLINE_PCT)
        /*
         * IPT mode: the connected central device performs the rest of the CS
         * setup (config creation, security enable, procedure parameters and
         * enable). The reflector does not set procedure parameters or expose
         * the Ranging Service. The reflector reboots on disconnect, so the
         * outer loop simply re-waits for the next connection (moot in normal
         * operation but kept for symmetry with the RAS path).
         */
        continue;
#else   // IS_ENABLED(CONFIG_MARS_CS_INLINE_PCT)
        k_sem_take(&sem_config, K_FOREVER);

        const uint8_t ANTENNA_CONFIG         = antenna_get_config_for_role(BT_CONN_LE_CS_ROLE_REFLECTOR);
        const uint8_t PREFERRED_PEER_ANTENNA = antenna_get_peer_mask();

        LOG_INF("Local antennas: %d, paths: %d, using config: %d, preferred peer antenna: %d",
                CONFIG_BT_CTLR_SDC_CS_NUM_ANTENNAS,
                CONFIG_BT_CTLR_SDC_CS_MAX_ANTENNA_PATHS,
                ANTENNA_CONFIG,
                PREFERRED_PEER_ANTENNA);

        /* The subevent length suggestions deliberately span the full usable
         * spec range (1250–75000 us; 1250 is the HCI-specified floor, see
         * zephyr/include/zephyr/bluetooth/cs.h) so that any subevent length
         * the initiator computes from its negotiated config intersects this
         * window. */
        const struct bt_le_cs_set_procedure_parameters_param procedure_params = {
            .config_id                     = 0,
            .max_procedure_len             = 1000,
            .min_procedure_interval        = 1,
            .max_procedure_interval        = 100,
            .max_procedure_count           = 0,
            .min_subevent_len              = 1250,
            .max_subevent_len              = 75000,
            .tone_antenna_config_selection = ANTENNA_CONFIG,
            .phy                           = BT_LE_CS_PROCEDURE_PHY_2M,
            .tx_power_delta                = 0x80,
            .preferred_peer_antenna        = PREFERRED_PEER_ANTENNA,
            .snr_control_initiator         = BT_LE_CS_SNR_CONTROL_NOT_USED,
            .snr_control_reflector         = BT_LE_CS_SNR_CONTROL_NOT_USED,
        };

        err = bt_le_cs_set_procedure_parameters(gp_connection, &procedure_params);
        if (err)
        {
            LOG_ERR("Failed to set procedure parameters (err %d)", err);
            return 0;
        }
#endif  // IS_ENABLED(CONFIG_MARS_CS_INLINE_PCT)
    }

    return 0;
}
