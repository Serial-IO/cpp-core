export module cpp_core:serial_set_write_callback;

#pragma GCC visibility push(default)

/**
 * @brief Register a callback that is invoked whenever bytes are written.
 *
 * Pass `nullptr` to disable the callback.
 *
 * @param callback_fn Function receiving the number of bytes that have just been written.
 */
export extern "C" void serialSetWriteCallback(void (*callback_fn)(int bytes_written));

#pragma GCC visibility pop
