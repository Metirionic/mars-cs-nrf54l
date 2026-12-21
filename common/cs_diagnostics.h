/*
 * Copyright (c) 2026 Metirionic
 *
 * SPDX-License-Identifier: MIT
 */

/** @file
 * @brief Channel Sounding configuration and procedure diagnostics.
 */

#ifndef CS_DIAGNOSTICS_H
#define CS_DIAGNOSTICS_H

#include <stdint.h>
#include <zephyr/bluetooth/conn.h>

/** @brief Log a successfully negotiated CS configuration. */
void cs_log_config(const struct bt_conn_le_cs_config * config);

/** @brief Log a procedure-enable result; params is required only when status indicates success. */
void cs_log_procedure(uint8_t status, const struct bt_conn_le_cs_procedure_enable_complete * params);

#endif  // CS_DIAGNOSTICS_H
