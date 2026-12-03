import std;
import cpp_core;

extern "C" void meta(cpp_core::Meta *out)
{
    if (out != nullptr)
    {
        *out = cpp_core::Meta{};
    }
}

extern "C" auto serialOpen(const char *, const cpp_core::SerialConfig *config, ErrorCallbackT) -> std::intptr_t
{
    return config->baudrate == 115'200 ? 42 : -1;
}

extern "C" auto serialInBytesWaiting(std::int64_t handle, ErrorCallbackT) -> int
{
    return handle == 42 ? 7 : -1;
}
