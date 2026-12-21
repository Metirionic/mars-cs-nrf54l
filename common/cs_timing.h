/* SPDX-License-Identifier: MIT */

#ifndef MARS_CS_TIMING_H_
#define MARS_CS_TIMING_H_

#include <stdint.h>
#include <zephyr/bluetooth/conn.h>

/** Maximum number of steps supported by the single-subevent timing model. */
#define CS_MAX_STEPS_PER_SUBEVENT 160U

struct cs_timing_budget
{
    /** Mode durations including one T_FCS period per step. */
    uint32_t step_us[4];
    /** Non-mode-0 count for the budgeted sequence, including reused-channel RTT steps. */
    uint32_t non_mode0_steps;
    /** Submode count giving the longest permitted sequence. */
    uint32_t sub_mode_steps;
    /** Upper bound for the air time, without a controller scheduling margin. */
    uint32_t duration_us;
    /** Subevent duration including the controller margin, in microseconds. */
    uint32_t subevent_len_us;
    /** Minimum connection interval, rounded up to 1.25 ms units. */
    uint16_t connection_interval_units;
    /** Maximum procedure duration, rounded up to 625 us units. */
    uint16_t max_procedure_units;
};

/**
 * Budget one complete channel-map sweep, including map repetitions, and size
 * the subevent, procedure window and connection interval with scheduling margins.
 *
 * Uses Core Vol 6, Part H, sections 2, 4.2, 4.3 and 4.4.3 and the SDC's 10 us
 * antenna switching time. Submode insertion is randomized; duration_us bounds
 * every allowed sequence rather than predicting the controller's random choices.
 * Only channel selection 3b is supported.
 * Main-mode repetitions apply across subevents and therefore do not occur here.
 * Returns -EINVAL for invalid inputs or -ENOTSUP for unsupported configurations.
 */
int cs_timing_calculate(const struct bt_conn_le_cs_config * p_config,
                        uint8_t                             antenna_paths,
                        struct cs_timing_budget *           p_budget);

#endif /* MARS_CS_TIMING_H_ */
