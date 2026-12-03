export module cpp_core:serial_get_baudrate;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Query the current baud rate of an open serial port.
 *
 * Reads back the baud rate that the OS driver is currently using. Useful for
 * verifying that serialOpen() or serialSetBaudrate() applied the requested
 * value.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return Current baud rate in bit/s (>= 300) or a negative error code from ::cpp_core::StatusCode.
 */
export extern "C" auto serialGetBaudrate(std::int64_t handle, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
