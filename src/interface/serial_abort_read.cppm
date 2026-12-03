export module cpp_core:serial_abort_read;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Abort a blocking read operation running in a different thread.
 *
 * The target read function returns immediately with
 * ::cpp_core::StatusCode::Io::kAbortReadError.
 *
 * @param handle Port handle.
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 0 on success or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialAbortRead(std::int64_t handle, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
