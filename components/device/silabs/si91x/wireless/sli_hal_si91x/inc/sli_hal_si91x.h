/***************************************************************************/ /**
 * @file sli_hal_si91x.h
 * @brief
 *******************************************************************************
 * # License
 * <b>Copyright 2025 Silicon Laboratories Inc. www.silabs.com</b>
 *******************************************************************************
 *
 * SPDX-License-Identifier: Zlib
 *
 * The licensor of this software is Silicon Laboratories Inc.
 *
 * This software is provided 'as-is', without any express or implied
 * warranty. In no event will the authors be held liable for any damages
 * arising from the use of this software.
 *
 * Permission is granted to anyone to use this software for any purpose,
 * including commercial applications, and to alter it and redistribute it
 * freely, subject to the following restrictions:
 *
 * 1. The origin of this software must not be misrepresented; you must not
 *    claim that you wrote the original software. If you use this software
 *    in a product, an acknowledgment in the product documentation would be
 *    appreciated but is not required.
 * 2. Altered source versions must be plainly marked as such, and must not be
 *    misrepresented as being the original software.
 * 3. This notice may not be removed or altered from any source distribution.
 *
 ******************************************************************************/

#ifndef _SLI_HAL_SI91X_H_
#define _SLI_HAL_SI91X_H_

#include "sli_routing_utility_types.h"
#include "sli_hal_si91x_constants.h"
#include "sli_code_classification.h"
#include <stdbool.h>
#include <stdint.h>

/**
 * @brief Snapshot of the HAL state, intended for diagnostics.
 */
typedef struct {
  uint32_t wifi_tx_queue_count; ///< Number of packets waiting in the Wi-Fi TX queue.
  uint32_t ble_tx_queue_count;  ///< Number of packets waiting in the BLE TX queue.
  uint32_t rx_queue_count;      ///< Number of packets waiting in the RX queue.
  uint32_t pending_events;      ///< HAL thread event flags set but not yet consumed by the HAL thread.
  bool is_global_frame_pending; ///< Whether TX is held back until the NWP answers a global frame.
  bool is_tx_in_progress;       ///< Whether a frame is being handed to the NWP right now.
  uint16_t tx_frame_type;       ///< Frame type of the frame being handed to the NWP, or of the last one.
  uint16_t tx_length;           ///< Payload length of the frame being handed to the NWP, or of the last one.
  uint8_t tx_queue_id;          ///< NWP queue of the frame being handed to the NWP, or of the last one.
} sli_hal_si91x_diagnostics_t;

/**
 * @brief Initialize the HAL instance.
 *        This API is responsible for initializing all the components, tasks and variables/resources
 *        required for the operation of HAL Component
 *
 * @return Status of the initialization.
 */
SL_CODE_CLASSIFY(SL_CODE_COMPONENT_SLI_HAL_SI91X, SL_CODE_CLASS_TIME_CRITICAL)
sl_status_t sli_hal_si91x_init(void);

/**
 * @brief Send command packet to HAL instance.
 *        This API is responsible for sending command to the HAL layer which
 *        will send it ultimately to the NWP.
 *
 * @param[in] packet Pointer to command packet.
 * @param[in] packet_size Command packet buffer size.
 * @param[in] packet_status_handler Pointer to function which will be invoked by HAL layer to Acknowledge Packet TX in case of Asynchronous behavior of send. 
 * @param[in] context Pointer to component specific context pointer.   
 *
 * @return Status of the TX API.
 *         This API should return SL_STATUS_OK if the API succeeds in sending data synchronously.
 *         This API should return SL_STATUS_IN_PROGRESS if the API is sending data asynchronously in which case the sender has to wait for TX Acknowledgement.
 *         This API should return appropriate error values for all other error cases
 */
SL_CODE_CLASSIFY(SL_CODE_COMPONENT_SLI_HAL_SI91X, SL_CODE_CLASS_TIME_CRITICAL)
sl_status_t sli_hal_si91x_command_send_packet(void *packet,
                                              uint32_t packet_size,
                                              sli_routing_utility_packet_status_handler_t packet_status_handler,
                                              void *context);

/**
 * @brief Send data packet to HAL instance.
 *        This API is responsible for sending data to the HAL layer which
 *        will send it ultimately to the NWP.
 *
 * @param[in] packet Pointer to data packet.
 * @param[in] packet_size Data packet buffer size.
 * @param[in] packet_status_handler Pointer to function which will be invoked by HAL layer to Acknowledge Packet TX in case of Asynchronous behavior of send. 
 * @param[in] context Pointer to component specific context pointer.   
 *
 * @return Status of the TX API.
 *         This API should return SL_STATUS_OK if the API succeeds in sending data synchronously.
 *         This API should return SL_STATUS_IN_PROGRESS if the API is sending data asynchronously in which case the sender has to wait for TX Acknowledgement.
 *         This API should return appropriate error values for all other error cases
 */
SL_CODE_CLASSIFY(SL_CODE_COMPONENT_SLI_HAL_SI91X, SL_CODE_CLASS_TIME_CRITICAL)
sl_status_t sli_hal_si91x_data_send_packet(void *packet,
                                           uint32_t packet_size,
                                           sli_routing_utility_packet_status_handler_t packet_status_handler,
                                           void *context);

/**
 * @brief Send common packet to HAL instance.
 *        This API is responsible for sending common packet to the HAL layer which
 *        will send it ultimately to the NWP.
 *
 * @param[in] packet Pointer to common packet.
 * @param[in] packet_size Common packet buffer size.
 * @param[in] packet_status_handler Pointer to function which will be invoked by HAL layer to Acknowledge Packet TX in case of Asynchronous behavior of send. 
 * @param[in] context Pointer to component specific context pointer.   
 *
 * @return Status of the TX API.
 *         This API should return SL_STATUS_OK if the API succeeds in sending data synchronously.
 *         This API should return SL_STATUS_IN_PROGRESS if the API is sending data asynchronously in which case the sender has to wait for TX Acknowledgement.
 *         This API should return appropriate error values for all other error cases
 */
SL_CODE_CLASSIFY(SL_CODE_COMPONENT_SLI_HAL_SI91X, SL_CODE_CLASS_TIME_CRITICAL)
sl_status_t sli_hal_si91x_common_send_packet(void *packet,
                                             uint32_t packet_size,
                                             sli_routing_utility_packet_status_handler_t packet_status_handler,
                                             void *context);

/**
 * @brief Send BLE packet to HAL instance.
 *        This API is responsible for sending BLE packet to the HAL layer which
 *        will send it ultimately to the NWP.
 *
 * @param[in] packet Pointer to BLE packet.
 * @param[in] packet_size BLE packet buffer size.
 * @param[in] packet_status_handler Pointer to function which will be invoked by HAL layer to Acknowledge Packet TX in case of Asynchronous behavior of send. 
 * @param[in] context Pointer to component specific context pointer.   
 *
 * @return Status of the TX API.
 *         This API should return SL_STATUS_OK if the API succeeds in sending data synchronously.
 *         This API should return SL_STATUS_IN_PROGRESS if the API is sending data asynchronously in which case the sender has to wait for TX Acknowledgement.
 *         This API should return appropriate error values for all other error cases
 */
SL_CODE_CLASSIFY(SL_CODE_COMPONENT_SLI_HAL_SI91X, SL_CODE_CLASS_TIME_CRITICAL)
sl_status_t sli_hal_si91x_ble_send_packet(void *packet,
                                          uint32_t packet_size,
                                          sli_routing_utility_packet_status_handler_t packet_status_handler,
                                          void *context);

/**
 * @brief Deinitialize the HAL instance.
 *        This API is responsible for de-initializing and freeing all the resources initialized
 *        by sli_si91x_hal_init().
 *
 *
 * @return Status of the deinitialization.
 */
SL_CODE_CLASSIFY(SL_CODE_COMPONENT_SLI_HAL_SI91X, SL_CODE_CLASS_TIME_CRITICAL)
sl_status_t sli_hal_si91x_deinit(void);

/**
 * @brief Notify the HAL of events (e.g. RX data ready).
 *        Used by NCP host or transport layer to wake the HAL thread.
 *
 * @param[in] flags Event flags (e.g. SLI_HAL_SI91X_RX_EVENT).
 * @return Status of the operation.
 */
SL_CODE_CLASSIFY(SL_CODE_COMPONENT_SLI_HAL_SI91X, SL_CODE_CLASS_TIME_CRITICAL)
sl_status_t sli_hal_si91x_notify_events(uint32_t flags);

/**
 * @brief Gets the thread priority of the HAL thread.
 *
 * This function returns the thread priority of the HAL thread.
 *
 * @return osPriority_t Thread priority of the HAL thread.
 */
osPriority_t sli_hal_si91x_get_thread_priority(void);

/**
 * @brief Get a snapshot of the HAL state.
 *
 * Intended for diagnostics: the result may change as soon as the call returns.
 *
 * @param[out] diagnostics Pointer to the structure that receives the snapshot.
 *
 * @return SL_STATUS_OK on success, SL_STATUS_NOT_INITIALIZED if the HAL is not initialized.
 */
sl_status_t sli_hal_si91x_get_diagnostics(sli_hal_si91x_diagnostics_t *diagnostics);

#endif // _SLI_HAL_SI91X_H_