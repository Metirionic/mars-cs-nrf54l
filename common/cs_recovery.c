/*
 * Copyright (c) 2026 Metirionic
 *
 * SPDX-License-Identifier: MIT
 */

/** @file
 * @brief Disconnect and reboot recovery with a timed fallback.
 */

#include "cs_recovery.h"

#include <zephyr/kernel.h>
#include <zephyr/sys/reboot.h>

/** @brief Reboot if notification or disconnect has stalled. */
static void reboot_fallback_handler(struct k_timer * timer)
{
    ARG_UNUSED(timer);

    sys_reboot(SYS_REBOOT_COLD);
}

static K_TIMER_DEFINE(reboot_fallback, reboot_fallback_handler, NULL);

/** @brief Arm the reboot timer before any potentially blocking recovery work. */
void cs_recovery_arm_fallback(void)
{
    k_timer_start(&reboot_fallback, K_MSEC(2000), K_NO_WAIT);
}

/** @brief Disconnect to trigger the application's reboot, or reboot immediately on failure. */
void cs_recovery_disconnect_or_reboot(struct bt_conn * conn)
{
    if (conn != NULL && bt_conn_disconnect(conn, BT_HCI_ERR_LOCALHOST_TERM_CONN) == 0)
    {
        return;
    }

    sys_reboot(SYS_REBOOT_COLD);
}
