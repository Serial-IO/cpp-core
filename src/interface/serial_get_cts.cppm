export module cpp_core:serial_get_cts;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Read the current state of the Clear To Send (CTS) input line.
 *
 * CTS is asserted by the remote device to indicate it is ready to receive
 * data. Polling this line is useful when manual flow-control logic is
 * required instead of (or in addition to) automatic RTS/CTS flow control.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 1 if asserted (HIGH), 0 if de-asserted (LOW), or a negative error code from ::cpp_core::StatusCode.
 */
export extern "C" auto serialGetCts(std::int64_t handle, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
