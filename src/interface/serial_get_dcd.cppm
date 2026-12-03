export module cpp_core:serial_get_dcd;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Read the current state of the Data Carrier Detect (DCD) input line.
 *
 * DCD is asserted by a modem when a carrier signal has been detected on the
 * telephone line. For direct serial links it can serve as a general-purpose
 * "connection alive" indicator.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 1 if asserted (HIGH), 0 if de-asserted (LOW), or a negative error code from ::cpp_core::StatusCode.
 */
export extern "C" auto serialGetDcd(std::int64_t handle, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
