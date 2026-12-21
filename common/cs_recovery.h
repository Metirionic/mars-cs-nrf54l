/*
 * Copyright (c) 2026 Metirionic
 *
 * SPDX-License-Identifier: MIT
 */

/** @file
 * @brief Disconnect and reboot recovery with a timed fallback.
 */

#ifndef CS_RECOVERY_H
#define CS_RECOVERY_H

#include <zephyr/bluetooth/conn.h>

/** @brief Arm a two-second reboot fallback before notification or disconnect can block. */
void cs_recovery_arm_fallback(void);

/**
 * @brief Disconnect the peer, or reboot immediately when no disconnect can be started.
 *
 * Call from a thread after cs_recovery_arm_fallback(). A successful disconnect
 * relies on the application's disconnection callback to reboot; the timer remains armed.
 * The connection is borrowed and may be NULL.
 */
void cs_recovery_disconnect_or_reboot(struct bt_conn * conn);

#endif  // CS_RECOVERY_H
