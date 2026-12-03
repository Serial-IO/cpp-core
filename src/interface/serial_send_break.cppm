export module cpp_core:serial_send_break;

import std;
import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Send a break condition on the serial line.
 *
 * A break is a sustained logic-LOW that lasts longer than a normal
 * character frame. Many protocols rely on it:
 *
 * - **DMX512**: A break of >= 88 us marks the start of a new frame.
 * - **LIN bus**: The master starts each frame with a 13-bit break.
 * - **MODBUS RTU**: Some implementations use break for frame sync.
 *
 * The @p duration_ms parameter is a *minimum* - the actual break may be
 * slightly longer due to OS scheduling.
 *
 * @param handle Port handle obtained from serialOpen().
 * @param duration_ms Break duration in milliseconds (> 0).
 * @param error_callback [optional] Callback to invoke on error. Default is `nullptr`.
 * @return 0 on success or a negative error code from ::cpp_core::StatusCode on error.
 */
export extern "C" auto serialSendBreak(std::int64_t handle, int duration_ms, ErrorCallbackT error_callback = nullptr)
    -> int;

#pragma GCC visibility pop
