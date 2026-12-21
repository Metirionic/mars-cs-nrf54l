/* SPDX-License-Identifier: MIT */

#include "cs_timing.h"

#include <errno.h>
#include <stdint.h>
#include <zephyr/sys/util.h>

#define CS_T_SW_US 10U
#define CS_T_RD_US 5U
#define CS_T_GD_US 10U
#define CS_T_FM_US 80U

/** @brief Controller overhead inside the subevent, beyond calculated air time. */
#define CS_SUBEVENT_MARGIN_US 50U
#define CS_ACL_EVENT_US       7500U
#define CS_INTERVAL_MARGIN_US 5000U
/** @brief Extra margin on the SDC's outer CS event scheduling window. */
#define CS_EVENT_MARGIN_US 3000U


int cs_timing_calculate(const struct bt_conn_le_cs_config * p_config,
                        uint8_t                             antenna_paths,
                        struct cs_timing_budget *           p_budget)
{
    if (p_config == NULL || p_budget == NULL || antenna_paths < 1 || antenna_paths > 4 || p_config->mode_0_steps == 0 ||
        p_config->channel_map_repetition == 0)
    {
        return -EINVAL;
    }
    if (p_config->channel_selection_type != BT_CONN_LE_CS_CHSEL_TYPE_3B)
    {
        /* Algorithm 3c does not have the same simple channel-count model. */
        return -ENOTSUP;
    }

    uint32_t sync_us;
    uint32_t bits_per_us;
    switch (p_config->cs_sync_phy)
    {
    case BT_CONN_LE_CS_SYNC_1M_PHY:
        sync_us     = 44U;
        bits_per_us = 1U;
        break;
    case BT_CONN_LE_CS_SYNC_2M_PHY:
    case BT_CONN_LE_CS_SYNC_2M_2BT_PHY:
        sync_us     = 26U;
        bits_per_us = 2U;
        break;
    default:
        return -ENOTSUP;
    }

    uint32_t sequence_bits;
    switch (p_config->rtt_type)
    {
    case BT_CONN_LE_CS_RTT_TYPE_AA_ONLY:
        sequence_bits = 0U;
        break;
    case BT_CONN_LE_CS_RTT_TYPE_32_BIT_SOUNDING:
    case BT_CONN_LE_CS_RTT_TYPE_32_BIT_RANDOM:
        sequence_bits = 32U;
        break;
    case BT_CONN_LE_CS_RTT_TYPE_64_BIT_RANDOM:
        sequence_bits = 64U;
        break;
    case BT_CONN_LE_CS_RTT_TYPE_96_BIT_SOUNDING:
    case BT_CONN_LE_CS_RTT_TYPE_96_BIT_RANDOM:
        sequence_bits = 96U;
        break;
    case BT_CONN_LE_CS_RTT_TYPE_128_BIT_RANDOM:
        sequence_bits = 128U;
        break;
    default:
        return -ENOTSUP;
    }

    const uint8_t main_mode = BT_CONN_LE_CS_MODE_MAIN_MODE_PART(p_config->mode);
    const uint8_t sub_mode  = BT_CONN_LE_CS_MODE_SUB_MODE_PART(p_config->mode);
    if (main_mode < 1 || main_mode > 3 ||
        (sub_mode != 0 && !((main_mode == 2 && (sub_mode == 1 || sub_mode == 3)) || (main_mode == 3 && sub_mode == 2))))
    {
        return -EINVAL;
    }
    if (sub_mode != 0 &&
        (p_config->min_main_mode_steps == 0 || p_config->min_main_mode_steps > p_config->max_main_mode_steps))
    {
        return -EINVAL;
    }

    struct cs_timing_budget budget      = {0};
    const uint32_t          hop_us      = p_config->t_fcs_time_us;
    const uint32_t          ramp_us     = 2U * CS_T_RD_US;
    const uint32_t          tone_us     = (CS_T_SW_US + p_config->t_pm_time_us) * (antenna_paths + 1U);
    const uint32_t          rtt_sync_us = sync_us + sequence_bits / bits_per_us;

    /* Charge T_FCS once per step, covering the initial frequency change too. */
    budget.step_us[0] = 2U * sync_us + ramp_us + CS_T_GD_US + CS_T_FM_US + p_config->t_ip1_time_us + hop_us;
    budget.step_us[1] = 2U * rtt_sync_us + ramp_us + p_config->t_ip1_time_us + hop_us;
    budget.step_us[2] = 2U * tone_us + ramp_us + p_config->t_ip2_time_us + hop_us;
    budget.step_us[3] = 2U * (rtt_sync_us + CS_T_GD_US + tone_us) + ramp_us + p_config->t_ip2_time_us + hop_us;

    uint32_t channels = 0;
    for (size_t i = 0; i < sizeof(p_config->channel_map); i++)
    {
        channels += POPCOUNT(p_config->channel_map[i]);
    }
    if (channels == 0)
    {
        return -EINVAL;
    }
    const uint32_t channel_steps   = channels * p_config->channel_map_repetition;
    uint32_t       main_mode_steps = channel_steps;
    budget.non_mode0_steps         = channel_steps;
    if (sub_mode == 1)
    {
        /* Submode 1 adds RTT steps without consuming channel entries.
         * Use the minimum main-mode group size to budget the most extra RTT steps.
         */
        budget.sub_mode_steps = channel_steps / p_config->min_main_mode_steps;
        budget.non_mode0_steps += budget.sub_mode_steps;
    }
    else if (sub_mode != 0)
    {
        /* Submodes 2 and 3 replace main-mode steps in the channel sequence.
         * To maximize total duration, use the most submode steps allowed when
         * they take longer, or the fewest when they take less time.
         */
        const uint32_t run_length = budget.step_us[sub_mode] > budget.step_us[main_mode]
                                        ? p_config->min_main_mode_steps
                                        : p_config->max_main_mode_steps;
        budget.sub_mode_steps     = channel_steps / (run_length + 1U);
        main_mode_steps -= budget.sub_mode_steps;
    }
    if (budget.non_mode0_steps + p_config->mode_0_steps > CS_MAX_STEPS_PER_SUBEVENT)
    {
        /* Reject sequences exceeding the step limit, including extra submode-1 steps. */
        return -ENOTSUP;
    }
    budget.duration_us     = p_config->mode_0_steps * budget.step_us[0] + main_mode_steps * budget.step_us[main_mode] +
                             budget.sub_mode_steps * budget.step_us[sub_mode];
    budget.subevent_len_us = budget.duration_us + CS_SUBEVENT_MARGIN_US;
    const uint32_t cs_event_len_us   = budget.subevent_len_us + CS_EVENT_MARGIN_US;
    const uint32_t min_interval_us   = cs_event_len_us + CS_ACL_EVENT_US + CS_INTERVAL_MARGIN_US;
    budget.connection_interval_units = (uint16_t)DIV_ROUND_UP(min_interval_us, 1250U);
    budget.max_procedure_units       = (uint16_t)MIN(DIV_ROUND_UP(cs_event_len_us, 625U), UINT16_MAX);
    *p_budget                        = budget;
    return 0;
}
