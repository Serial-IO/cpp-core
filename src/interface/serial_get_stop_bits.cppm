export module cpp_core:serial_get_stop_bits;

import std;
import :error_callback;
import :serial_types;

#pragma GCC visibility push(default)

/**
 * @brief Query the current stop-bit setting of an open serial port.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return Current stop-bit setting. On error, the underlying integer value is a negative error code from
 * ::cpp_core::StatusCode.
 */
export extern "C" auto serialGetStopBits(std::int64_t handle, ErrorCallbackT error_callback = nullptr)
    -> cpp_core::StopBits;

#pragma GCC visibility pop
