export module cpp_core:serial_get_ri;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Read the current state of the Ring Indicator (RI) input line.
 *
 * RI is asserted by a modem to signal an incoming call. On non-modem
 * hardware it can be repurposed as a general-purpose input signal.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 1 if asserted (HIGH), 0 if de-asserted (LOW), or a negative error code from ::cpp_core::StatusCode.
 */
export extern "C" auto serialGetRi(std::int64_t handle, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
