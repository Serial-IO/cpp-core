export module cpp_core:serial_in_bytes_waiting;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Query how many bytes are immediately available to read.
 *
 * The number reflects the size of the driver's RX FIFO **after** accounting
 * for data already consumed by the application.  A value of `0` therefore
 * means a read call would have to wait for the next byte to arrive.
 *
 * @code{.cpp}
 * constexpr cpp_core::SerialTimeoutConfig timeout{.timeout_ms = 0, .multiplier = 1};
 * int pending = serialInBytesWaiting(h);
 * if (pending > 0) {
 *     serialRead(h, buf, pending, &timeout); // returns immediately
 * }
 * @endcode
 *
 * @param handle Port handle.
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return Bytes available for instant reading or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialInBytesWaiting(std::int64_t handle, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
