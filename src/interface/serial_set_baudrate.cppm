export module cpp_core:serial_set_baudrate;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Change the baud rate of an already-open serial port.
 *
 * The new rate takes effect immediately without closing and re-opening the
 * port. All other line settings (data bits, parity, stop bits, flow control)
 * remain unchanged.
 *
 * Typical use-case: a bootloader handshake starts at a safe 9600 baud and
 * then both sides switch to a higher speed for the actual data transfer.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param baudrate New baud rate in bit/s (>= 300).
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 0 on success or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialSetBaudrate(std::int64_t handle, int baudrate, ErrorCallbackT error_callback = nullptr)
    -> int;

#pragma GCC visibility pop
