export module cpp_core:serial_clear_buffer_in;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Clear (flush) the device's input buffer.
 *
 * Discards every byte the driver has already received but the application
 * has not yet read.
 *
 * @param handle Port handle.
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 0 on success or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialClearBufferIn(std::int64_t handle, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
