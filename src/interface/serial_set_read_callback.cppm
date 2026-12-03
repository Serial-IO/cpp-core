export module cpp_core:serial_set_read_callback;

#pragma GCC visibility push(default)

/**
 * @brief Register a callback that is invoked whenever bytes are read.
 *
 * Pass `nullptr` to disable the callback.
 *
 * @param callback_fn Function receiving the number of bytes that have just been read.
 */
export extern "C" void serialSetReadCallback(void (*callback_fn)(int bytes_read));

#pragma GCC visibility pop
