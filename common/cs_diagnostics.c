/*
 * Copyright (c) 2026 Metirionic
 *
 * SPDX-License-Identifier: MIT
 */

/** @file
 * @brief Channel Sounding configuration and procedure diagnostics.
 */

#include "cs_diagnostics.h"

#include <zephyr/logging/log.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/util.h>

LOG_MODULE_DECLARE(app_main, LOG_LEVEL_INF);

/** @brief Log a successfully negotiated CS configuration. */
void cs_log_config(const struct bt_conn_le_cs_config * config)
{
    const char * mode_str[5]       = {"Unused", "1 (RTT)", "2 (PBR)", "3 (RTT + PBR)", "Invalid"};
    const char * role_str[3]       = {"Initiator", "Reflector", "Invalid"};
    const char * rtt_type_str[8]   = {"AA only",
                                      "32-bit sounding",
                                      "96-bit sounding",
                                      "32-bit random",
                                      "64-bit random",
                                      "96-bit random",
                                      "128-bit random",
                                      "Invalid"};
    const char * phy_str[4]        = {"Invalid", "LE 1M PHY", "LE 2M PHY", "LE 2M 2BT PHY"};
    const char * chsel_type_str[3] = {"Algorithm #3b", "Algorithm #3c", "Invalid"};
    const char * ch3c_shape_str[3] = {"Hat shape", "X shape", "Invalid"};

    uint8_t mode_idx       = config->mode > 0 && config->mode < 4 ? config->mode : 4;
    uint8_t role_idx       = MIN(config->role, 2);
    uint8_t rtt_type_idx   = MIN(config->rtt_type, 7);
    uint8_t phy_idx        = config->cs_sync_phy > 0 && config->cs_sync_phy < 4 ? config->cs_sync_phy : 0;
    uint8_t chsel_type_idx = MIN(config->channel_selection_type, 2);
    uint8_t ch3c_shape_idx = MIN(config->ch3c_shape, 2);

    LOG_INF(
        "CS config creation complete.\n"
        " - id: %u\n"
        " - mode: %s\n"
        " - min_main_mode_steps: %u\n"
        " - max_main_mode_steps: %u\n"
        " - main_mode_repetition: %u\n"
        " - mode_0_steps: %u\n"
        " - role: %s\n"
        " - rtt_type: %s\n"
        " - cs_sync_phy: %s\n"
        " - channel_map_repetition: %u\n"
        " - channel_selection_type: %s\n"
        " - ch3c_shape: %s\n"
        " - ch3c_jump: %u\n"
        " - t_ip1_time_us: %u\n"
        " - t_ip2_time_us: %u\n"
        " - t_fcs_time_us: %u\n"
        " - t_pm_time_us: %u\n"
        " - channel_map: 0x%08X%08X%04X\n",
        config->id,
        mode_str[mode_idx],
        config->min_main_mode_steps,
        config->max_main_mode_steps,
        config->main_mode_repetition,
        config->mode_0_steps,
        role_str[role_idx],
        rtt_type_str[rtt_type_idx],
        phy_str[phy_idx],
        config->channel_map_repetition,
        chsel_type_str[chsel_type_idx],
        ch3c_shape_str[ch3c_shape_idx],
        config->ch3c_jump,
        config->t_ip1_time_us,
        config->t_ip2_time_us,
        config->t_fcs_time_us,
        config->t_pm_time_us,
        sys_get_le32(&config->channel_map[6]),
        sys_get_le32(&config->channel_map[2]),
        sys_get_le16(&config->channel_map[0]));
}

/** @brief Log whether CS procedures were enabled, disabled, or rejected. */
void cs_log_procedure(uint8_t status, const struct bt_conn_le_cs_procedure_enable_complete * params)
{
    if (status == BT_HCI_ERR_SUCCESS)
    {
        if (params->state == 1)
        {
            LOG_INF(
                "CS procedures enabled:\n"
                " - config ID: %u\n"
                " - antenna configuration index: %u\n"
                " - TX power: %d dbm\n"
                " - subevent length: %u us\n"
                " - subevents per event: %u\n"
                " - subevent interval: %u\n"
                " - event interval: %u\n"
                " - procedure interval: %u\n"
                " - procedure count: %u\n"
                " - maximum procedure length: %u",
                params->config_id,
                params->tone_antenna_config_selection,
                params->selected_tx_power,
                params->subevent_len,
                params->subevents_per_event,
                params->subevent_interval,
                params->event_interval,
                params->procedure_interval,
                params->procedure_count,
                params->max_procedure_len);
        }
        else
        {
            LOG_INF("CS procedures disabled.");
        }
    }
    else
    {
        LOG_WRN("CS procedures enable failed. (HCI status 0x%02x)", status);
    }
}
