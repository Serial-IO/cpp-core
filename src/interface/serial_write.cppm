export module cpp_core:serial_write;

import std;
import :error_callback;
import :serial_types;

#pragma GCC visibility push(default)

/**
 * @brief Write raw bytes to the serial port.
 *
 * Timeout handling mirrors serialRead(): `timeout_config->timeout_ms` applies
 * to the first byte, `timeout_ms * multiplier` to every subsequent one.
 *
 * @param handle Port handle.
 * @param buffer Data to transmit (must not be `nullptr`).
 * @param buffer_size Number of bytes in @p buffer (> 0).
 * @param timeout_config Timeout settings for this operation. Passing `nullptr` results in a failure.
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return Bytes written (may be 0 on timeout) or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialWrite(std::int64_t handle, const std::uint8_t *buffer, int buffer_size,
                                   const cpp_core::SerialTimeoutConfig *timeout_config,
                                   ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
