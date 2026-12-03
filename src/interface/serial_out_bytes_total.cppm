export module cpp_core:serial_out_bytes_total;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Total number of bytes transmitted since the port was opened.
 *
 * @param handle Port handle.
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return Total number of bytes written or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialOutBytesTotal(std::int64_t handle, ErrorCallbackT error_callback = nullptr)
    -> std::int64_t;

#pragma GCC visibility pop
