/*
 * Copyright (c) 2024 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: MIT
 */

/** @file
 *  @brief Shared BLE connection and Channel Sounding callbacks
 */

#include "ble_callbacks.h"

#include <dk_buttons_and_leds.h>
#include <errno.h>
#include <zephyr/bluetooth/cs.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/reboot.h>

#include "antenna.h"
#include "cs_diagnostics.h"

#define CON_STATUS_LED DK_LED1

LOG_MODULE_DECLARE(app_main, LOG_LEVEL_INF);

static struct bt_conn * gp_connection;

static struct ble_setup_completion * gp_setup_connected;
static struct ble_setup_completion * gp_setup_security;
static struct ble_setup_completion * gp_setup_remote_capabilities_obtained;
static struct ble_setup_completion * gp_setup_config_created;
static struct ble_setup_completion * gp_setup_cs_security_enabled;
static struct ble_setup_completion * gp_setup_procedure_enabled;

static bt_le_cs_subevent_data_available_cb gp_subevent_data_cb;
static bt_le_cs_config_created_cb          gp_config_created_cb;

/**
 * @brief Get the current BLE connection reference.
 */
struct bt_conn * ble_callbacks_get_connection(void)
{
    return gp_connection;
}

/** @brief Register setup results before starting BLE operations. */
void ble_callbacks_register(struct ble_setup_completion * p_setup_connected,
                            struct ble_setup_completion * p_setup_security,
                            struct ble_setup_completion * p_setup_remote_capabilities_obtained,
                            struct ble_setup_completion * p_setup_config_created,
                            struct ble_setup_completion * p_setup_cs_security_enabled,
                            struct ble_setup_completion * p_setup_procedure_enabled)
{
    gp_setup_procedure_enabled            = p_setup_procedure_enabled;
    gp_setup_connected                    = p_setup_connected;
    gp_setup_security                     = p_setup_security;
    gp_setup_remote_capabilities_obtained = p_setup_remote_capabilities_obtained;
    gp_setup_config_created               = p_setup_config_created;
    gp_setup_cs_security_enabled          = p_setup_cs_security_enabled;
}

/**
 * @brief Set the callback for CS subevent data available notifications.
 *
 * @param p_cb  Callback function pointer.
 */
void ble_callbacks_set_subevent_data_cb(bt_le_cs_subevent_data_available_cb p_cb)
{
    gp_subevent_data_cb = p_cb;
}

/**
 * @brief Set the callback for CS config creation notifications.
 *
 * @param p_cb  Callback function pointer.
 */
void ble_callbacks_set_config_created_cb(bt_le_cs_config_created_cb p_cb)
{
    gp_config_created_cb = p_cb;
}

/**
 * @brief Internal forwarder for CS subevent data available notifications.
 */
static void subevent_data_available_cb(struct bt_conn * p_conn, struct bt_conn_le_cs_subevent_result * p_result)
{
    if (gp_subevent_data_cb)
    {
        gp_subevent_data_cb(p_conn, p_result);
    }
}

/** @brief Callback for BLE connection established. */
static void connected_cb(struct bt_conn * p_conn, uint8_t err)
{
    char addr[BT_ADDR_LE_STR_LEN];

    (void)bt_addr_le_to_str(bt_conn_get_dst(p_conn), addr, sizeof(addr));
    LOG_INF("Connected to %s (err 0x%02X)", addr, err);

    if (err)
    {
        bt_conn_unref(p_conn);
        gp_connection = NULL;
        ble_setup_complete(gp_setup_connected, -ECONNREFUSED);
    }
    else
    {
        gp_connection = bt_conn_ref(p_conn);

        ble_setup_complete(gp_setup_connected, 0);

        dk_set_led_on(CON_STATUS_LED);
    }
}

/** @brief Callback for BLE disconnection — reboots the device. */
static void disconnected_cb(struct bt_conn * p_conn, uint8_t reason)
{
    LOG_INF("Disconnected (reason 0x%02X)", reason);

    bt_conn_unref(p_conn);
    gp_connection = NULL;

    dk_set_led_off(CON_STATUS_LED);

    sys_reboot(SYS_REBOOT_COLD);
}

/** @brief Callback for CS remote capabilities exchange completion. */
static void remote_capabilities_cb(struct bt_conn * p_conn, uint8_t status, struct bt_conn_le_cs_capabilities * params)
{
    ARG_UNUSED(p_conn);

    if (status == BT_HCI_ERR_SUCCESS)
    {
        antenna_set_peer_count(params->num_antennas_supported);
        LOG_INF("CS capability exchange completed. (peer antennas: %u)", params->num_antennas_supported);
        ble_setup_complete(gp_setup_remote_capabilities_obtained, 0);
    }
    else
    {
        LOG_WRN("CS capability exchange failed. (HCI status 0x%02x)", status);
        ble_setup_complete(gp_setup_remote_capabilities_obtained, -EIO);
    }
}

/** @brief Callback for CS config creation — logs config details and signals semaphore. */
static void config_create_cb(struct bt_conn * p_conn, uint8_t status, struct bt_conn_le_cs_config * config)
{
    ARG_UNUSED(p_conn);

    if (status == BT_HCI_ERR_SUCCESS)
    {
        cs_log_config(config);

        if (gp_config_created_cb)
        {
            gp_config_created_cb(config);
        }

        ble_setup_complete(gp_setup_config_created, 0);
    }
    else
    {
        LOG_WRN("CS config creation failed. (HCI status 0x%02x)", status);
        ble_setup_complete(gp_setup_config_created, -EIO);
    }
}

/** @brief Callback for CS security enable completion. */
static void security_enable_cb(struct bt_conn * p_conn, uint8_t status)
{
    ARG_UNUSED(p_conn);

    if (status == BT_HCI_ERR_SUCCESS)
    {
        LOG_INF("CS security enabled.");
        ble_setup_complete(gp_setup_cs_security_enabled, 0);
    }
    else
    {
        LOG_WRN("CS security enable failed. (HCI status 0x%02x)", status);
        ble_setup_complete(gp_setup_cs_security_enabled, -EIO);
    }
}

/** @brief Callback for CS procedure enable completion — logs procedure parameters. */
static void procedure_enable_cb(struct bt_conn *                                 p_conn,
                                uint8_t                                          status,
                                struct bt_conn_le_cs_procedure_enable_complete * params)
{
    ARG_UNUSED(p_conn);

    ble_setup_complete(gp_setup_procedure_enabled, status == BT_HCI_ERR_SUCCESS && params->state == 1 ? 0 : -EIO);

    cs_log_procedure(status, params);
}

/** @brief Callback for LE connection parameter request — rejects all updates. */
static bool le_param_req(struct bt_conn * p_conn, struct bt_le_conn_param * param)
{
    return false;
}

/** @brief Report security completion, including failure to reach the requested level. */
static void security_changed(struct bt_conn * p_conn, bt_security_t level, enum bt_security_err err)
{
    char addr[BT_ADDR_LE_STR_LEN];

    bt_addr_le_to_str(bt_conn_get_dst(p_conn), addr, sizeof(addr));

    if (err)
    {
        LOG_ERR("Security failed: %s level %u err %d %s", addr, level, err, bt_security_err_to_str(err));
        ble_setup_complete(gp_setup_security, -EACCES);
        return;
    }

    LOG_INF("Security changed: %s level %u", addr, level);
    ble_setup_complete(gp_setup_security, level >= BT_SECURITY_L2 ? 0 : -EACCES);
}

BT_CONN_CB_DEFINE(conn_cb) = {
    .connected                               = connected_cb,
    .disconnected                            = disconnected_cb,
    .le_param_req                            = le_param_req,
    .security_changed                        = security_changed,
    .le_cs_read_remote_capabilities_complete = remote_capabilities_cb,
    .le_cs_config_complete                   = config_create_cb,
    .le_cs_security_enable_complete          = security_enable_cb,
    .le_cs_procedure_enable_complete         = procedure_enable_cb,
    .le_cs_subevent_data_available           = subevent_data_available_cb,
};
