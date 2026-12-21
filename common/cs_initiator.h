/*
 * Copyright (c) 2024 Nordic Semiconductor ASA
 *
 * SPDX-License-Identifier: MIT
 */

/** @file
 *  @brief Shared Channel Sounding initiator connection and configuration flow
 */

#ifndef CS_INITIATOR_H
#define CS_INITIATOR_H

#include <stdint.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/cs.h>
#include <zephyr/kernel.h>
#include <zephyr/net_buf.h>

#include "antenna.h"
#include "mars_bluetooth_hci.h"

#if defined(CONFIG_BT_RAS_RREQ) || defined(CONFIG_BT_RAS_RRSP)
#include <bluetooth/services/ras.h>
#endif

/** @brief Sentinel value indicating no valid procedure counter. */
#define PROCEDURE_COUNTER_NONE (-1)
/** @brief Bytes per IPT step header: mode, channel, and data length. */
#define MARS_CS_IPT_STEP_FRAMING_LEN 3

/** @brief Maximum antenna paths supported by the configured controller. */
#define MARS_CS_MAX_ANTENNA_PATHS (CONFIG_BT_CTLR_SDC_CS_MAX_ANTENNA_PATHS)

/** @brief Maximum tones per mode-2 step: one per antenna path plus an extension slot. */
#define MARS_CS_MAX_TONE_COUNT ((unsigned int)(MARS_CS_MAX_ANTENNA_PATHS + 1))

#if defined(CONFIG_BT_RAS_RREQ) || defined(CONFIG_BT_RAS_RRSP)
/** @brief Bytes reserved for local step data in RAS mode. */
#define LOCAL_PROCEDURE_MEM                                                     \
    ((BT_RAS_MAX_STEPS_PER_PROCEDURE * sizeof(struct bt_le_cs_subevent_step)) + \
     (BT_RAS_MAX_STEPS_PER_PROCEDURE * BT_RAS_MAX_STEP_DATA_LEN))
#else
/* IPT buffers hold mode-0 calibration and mode-2 tone steps, each with a three-byte header. */
#define MARS_CS_IPT_MAX_STEPS_PER_PROCEDURE 256

#define MARS_CS_IPT_MODE_0_MAX_LEN \
    MAX(sizeof(struct bt_hci_le_cs_step_data_mode_0_initiator), sizeof(struct bt_hci_le_cs_step_data_mode_0_reflector))
#define MARS_CS_IPT_MODE_2_MAX_LEN                  \
    (sizeof(struct bt_hci_le_cs_step_data_mode_2) + \
     MARS_CS_MAX_TONE_COUNT * sizeof(struct bt_hci_le_cs_step_data_tone_info))

#define MARS_CS_IPT_MAX_STEP_DATA_LEN MAX(MARS_CS_IPT_MODE_0_MAX_LEN, MARS_CS_IPT_MODE_2_MAX_LEN)

#define LOCAL_PROCEDURE_MEM \
    (MARS_CS_IPT_MAX_STEPS_PER_PROCEDURE * (MARS_CS_IPT_STEP_FRAMING_LEN + MARS_CS_IPT_MAX_STEP_DATA_LEN))
#endif

/**
 * @brief Firmware CS settings and procedure interval.
 *
 * Setup derives procedure timing from the negotiated configuration and enables
 * all valid channels, replacing create_config.channel_map.
 */
struct cs_initiator_config
{
    struct bt_le_cs_create_config_params create_config; /**< CS configuration to create on both peers. */
    uint8_t                              procedure_phy; /**< Procedure PHY (e.g. BT_LE_CS_PROCEDURE_PHY_2M). */
    uint32_t min_procedure_interval; /**< Minimum interval between CS procedures (in connection events). */
    uint32_t max_procedure_interval; /**< Maximum interval between CS procedures (in connection events). */
};

/**
 * @brief Receive peer ranging data in realtime or on demand.
 *
 * @param p_conn          BLE connection reference.
 * @param ranging_counter Ranging counter of the delivered data.
 * @param err             0 on success, negative errno on error.
 */
typedef void (*cs_initiator_ranging_data_cb)(struct bt_conn * p_conn, uint16_t ranging_counter, int err);

/**
 * @brief Report available peer ranging data in on-demand mode.
 *
 * @param p_conn          BLE connection reference.
 * @param ranging_counter Ranging counter of the ready data.
 */
typedef void (*cs_initiator_ranging_data_ready_cb)(struct bt_conn * p_conn, uint16_t ranging_counter);

/**
 * @brief Receive the successfully negotiated CS configuration.
 * @param p_config The negotiated CS configuration.
 */
typedef void (*cs_initiator_config_created_cb)(struct bt_conn_le_cs_config * p_config);

/**
 * @brief Process a completed, non-empty IPT event pair on the consumer thread.
 *
 * Invoked by cs_initiator_consume_pending_event(); event pointers are valid only
 * during the callback.
 *
 * @param p_local_event Populated initiator event.
 * @param p_peer_event  Populated reflector event with identity PCT values.
 */
typedef void (*cs_initiator_process_subevent_cb)(SubeventResultEvent_t * p_local_event,
                                                 SubeventResultEvent_t * p_peer_event);

/** @brief Register the callback for received peer ranging data. */
void cs_initiator_set_ranging_data_cb(cs_initiator_ranging_data_cb cb);

/** @brief Register the callback for available on-demand peer ranging data. */
void cs_initiator_set_ranging_data_ready_cb(cs_initiator_ranging_data_ready_cb cb);

/** @brief Register the callback for successful CS configuration creation. */
void cs_initiator_set_config_created_cb(cs_initiator_config_created_cb cb);

/** @brief Register the callback run by the IPT event consumer. */
void cs_initiator_set_process_subevent_cb(cs_initiator_process_subevent_cb cb);

/**
 * @brief Connect to a peer and configure and enable CS procedures.
 *
 * Blocks until setup completes or fails. Call once after Bluetooth initialization;
 * reboot before retrying a failed setup.
 *
 * @param p_config Firmware CS settings and procedure interval.
 * @return 0 on success, negative errno on failure.
 */
int cs_initiator_start(const struct cs_initiator_config * p_config);

/** @brief Return the current BLE connection without adding a reference. */
struct bt_conn * cs_initiator_get_connection(void);

/** @brief Return the peer's RAS feature bits, or zero when RAS is disabled. */
uint32_t cs_initiator_get_ras_feature_bits(void);

/** @brief Return the local Bluetooth address encoded as a 64-bit integer. */
uint64_t cs_initiator_get_local_mac(void);

/** @brief Return the peer Bluetooth address encoded as a 64-bit integer. */
uint64_t cs_initiator_get_peer_mac(void);

/** @brief Return the shared local step buffer, retained until cs_initiator_give_sem_local_steps(). */
struct net_buf_simple * cs_initiator_get_local_steps(void);

/** @brief Return the shared peer step buffer (RAS requester only). */
struct net_buf_simple * cs_initiator_get_peer_steps(void);

/** @brief Return the local ranging counter, or PROCEDURE_COUNTER_NONE before the first procedure. */
int32_t cs_initiator_get_local_ranging_counter(void);

/** @brief Return the shared header storage for the latest local subevent. */
struct bt_conn_le_cs_subevent_result * cs_initiator_get_latest_subevent_header(void);

#if defined(CONFIG_BT_RAS_RREQ)
/** @brief Local subevent metadata and the length of its slice in the raw step buffer. */
struct cs_local_subevent
{
    struct bt_conn_le_cs_subevent_result result;
    uint16_t                             data_len;
};
/**
 * @brief Return subevent metadata, retained until cs_initiator_give_sem_local_steps().
 * @param p_count Receives the number of entries in the returned array.
 */
const struct cs_local_subevent * cs_initiator_get_subevents(size_t * p_count);
#endif
/** @brief Release the local step buffer for the next procedure and clear its subevent metadata. */
void cs_initiator_give_sem_local_steps(void);

/** @brief Signal that ranging data is ready for processing. */
void cs_initiator_give_sem_data_ready(void);

/** @brief Block until ranging data is ready for processing. */
void cs_initiator_take_sem_data_ready(void);

#if defined(CONFIG_MARS_CS_INLINE_PCT)
/**
 * @brief Wait for an IPT event pair, invoke its callback, and release it for reuse.
 *
 * Call from the main loop so blocking processing stays off the Bluetooth receive
 * thread. Event storage remains owned by the consumer until the callback returns.
 */
void cs_initiator_consume_pending_event(void);
#endif

#endif  // CS_INITIATOR_H
