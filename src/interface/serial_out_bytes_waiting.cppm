export module cpp_core:serial_out_bytes_waiting;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Return the number of bytes that have been accepted by the driver but not yet sent.
 *
 * Useful for gauging transmission progress in the background or for pacing
 * further writes to avoid unbounded buffering.
 *
 * @code{.c}
 * while (serialOutBytesWaiting(h) > 0) {
 *     usleep(1000); // wait 1 ms and poll again
 * }
 * @endcode
 *
 * @param handle Port handle.
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return Bytes still waiting in the TX FIFO or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialOutBytesWaiting(std::int64_t handle, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
