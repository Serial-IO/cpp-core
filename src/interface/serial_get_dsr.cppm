export module cpp_core:serial_get_dsr;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Read the current state of the Data Set Ready (DSR) input line.
 *
 * DSR is asserted by the remote device to indicate it is powered on and
 * ready to communicate. It is the counterpart to DTR.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 1 if asserted (HIGH), 0 if de-asserted (LOW), or a negative error code from ::cpp_core::StatusCode.
 */
export extern "C" auto serialGetDsr(std::int64_t handle, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
