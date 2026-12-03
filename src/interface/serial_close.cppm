export module cpp_core:serial_close;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Close a previously opened serial port.
 *
 * The handle becomes invalid after the call. Passing an already invalid
 * (<= 0) handle is a no-op.
 *
 * @param handle Handle obtained from serialOpen().
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 0 on success or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialClose(std::int64_t handle, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
