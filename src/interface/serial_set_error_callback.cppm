export module cpp_core:serial_set_error_callback;

import :error_callback;

#pragma GCC visibility push(default)

/**
 * @brief Register a callback that is invoked whenever an error occurs.
 *
 * Pass `nullptr` to disable the callback.
 *
 * @param error_callback Callback to invoke on any error, or `nullptr` to disable it.
 */
export extern "C" void serialSetErrorCallback(ErrorCallbackT error_callback);

#pragma GCC visibility pop
