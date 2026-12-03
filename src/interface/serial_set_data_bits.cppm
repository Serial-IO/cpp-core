export module cpp_core:serial_set_data_bits;

import std;
import :error_callback;
import :serial_types;

#pragma GCC visibility push(default)

/**
 * @brief Change the number of data bits on an already-open serial port.
 *
 * Takes effect immediately. All other line settings remain unchanged.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param data_bits Number of data bits.
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 0 on success or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialSetDataBits(std::int64_t handle, cpp_core::DataBits data_bits,
                                         ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
