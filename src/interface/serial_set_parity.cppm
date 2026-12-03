export module cpp_core:serial_set_parity;

import std;
import :error_callback;
import :serial_types;

#pragma GCC visibility push(default)

/**
 * @brief Change the parity setting on an already-open serial port.
 *
 * Takes effect immediately. All other line settings remain unchanged.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param parity Parity mode.
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 0 on success or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialSetParity(std::int64_t handle, cpp_core::Parity parity,
                                       ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
