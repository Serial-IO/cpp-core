export module cpp_core:error_callback;

export using ErrorCallbackT = void (*)(int error_code, const char *message);
