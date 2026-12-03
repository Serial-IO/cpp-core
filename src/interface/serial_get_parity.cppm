export module cpp_core:serial_get_parity;

import std;
import :error_callback;
import :serial_types;

#pragma GCC visibility push(default)

/**
 * @brief Query the current parity setting of an open serial port.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return Current parity mode. On error, the underlying integer value is a negative error code from
 * ::cpp_core::StatusCode.
 */
export extern "C" auto serialGetParity(std::int64_t handle, ErrorCallbackT error_callback = nullptr)
    -> cpp_core::Parity;

#pragma GCC visibility pop
