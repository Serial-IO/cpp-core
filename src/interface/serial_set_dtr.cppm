export module cpp_core:serial_set_dtr;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Set or clear the Data Terminal Ready (DTR) modem control line.
 *
 * DTR is commonly used for:
 * - Signalling readiness to the remote device.
 * - Triggering a board reset on Arduino-compatible hardware.
 * - Half-duplex direction control on RS-485 adapters.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param state Non-zero to assert (HIGH), zero to de-assert (LOW).
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 0 on success or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialSetDtr(std::int64_t handle, int state, ErrorCallbackT error_callback = nullptr) -> int;

#pragma GCC visibility pop
