export module cpp_core:result;

import std;
import :status;

export namespace cpp_core
{

// Enriched error type carrying a StatusCode and an optional message.
struct Error
{
    StatusCodeValue code;
    std::string message;

    constexpr explicit Error(StatusCodeValue code_in) noexcept : code(code_in)
    {
    }

    constexpr Error(StatusCodeValue code_in, std::string msg) : code(code_in), message(std::move(msg))
    {
    }

    [[nodiscard]] constexpr auto status() const noexcept -> int
    {
        return static_cast<int>(code);
    }

    [[nodiscard]] constexpr auto operator==(const Error &other) const noexcept -> bool
    {
        return code == other.code;
    }

    [[nodiscard]] constexpr auto operator==(StatusCodeValue code_in) const noexcept -> bool
    {
        return code == code_in;
    }
};

/**
 * Monadic result type: either a value T or a cpp_core::Error.
 * Wraps std::expected with ergonomic helpers tuned for this library.
 *   auto result = openPort()
 *       .transform([](auto h) { return h.fd(); })
 *       .or_else([](Error e) -> Result<int> { log(e); return std::unexpected(e); });
 */
template <typename T> using Result = std::expected<T, Error>;

// Convenience alias for void results (operations that only fail or succeed).
using Status = Result<void>;

// Factory helpers

template <typename T> [[nodiscard]] constexpr auto ok(T &&value) -> Result<std::remove_cvref_t<T>>
{
    return Result<std::remove_cvref_t<T>>{std::forward<T>(value)};
}

[[nodiscard]] constexpr auto ok() -> Status
{
    return {};
}

template <typename T = void> [[nodiscard]] constexpr auto fail(StatusCodeValue code) -> Result<T>
{
    return std::unexpected(Error{code});
}

template <typename T = void> [[nodiscard]] constexpr auto fail(StatusCodeValue code, std::string message) -> Result<T>
{
    return std::unexpected(Error{code, std::move(message)});
}

// Concept: anything that is a Result<U> for some U

// clang-format off
template <typename R>
concept IsResult = requires {
    typename R::value_type;
    typename R::error_type;
} && std::same_as<typename R::error_type, Error>;
// clang-format on

/**
 * Convert a failed Result/Status into the matching std::unexpected payload for
 * an immediate `return`.
 *
 * Usage:
 *   auto opened = openPort();
 *   if (!opened)
 *   {
 *       return forwardUnexpected(std::move(opened));
 *   }
 *   auto handle = std::move(opened).value();
 */
template <IsResult R> [[nodiscard]] constexpr auto forwardUnexpected(R &&result) -> std::unexpected<Error>
{
    return std::unexpected(std::forward<R>(result).error());
}

/**
 * Result -> C return code bridge
 * Converts a Result<int>/Status back into the C API convention (negative = error)
 * and optionally invokes the legacy ErrorCallbackT.
 */
template <typename T, typename Callback>
requires std::is_arithmetic_v<T>
constexpr auto toCResult(const Result<T> &result, Callback error_callback) -> T
{
    if (result.has_value())
    {
        return result.value();
    }
    const auto &err = result.error();
    if (error_callback != nullptr)
    {
        error_callback(err.status(), err.message.c_str());
    }
    return static_cast<T>(err.code);
}

inline auto toCStatus(const Status &result, auto error_callback) -> int
{
    if (result.has_value())
    {
        return 0;
    }
    const auto &err = result.error();
    if (error_callback != nullptr)
    {
        error_callback(err.status(), err.message.c_str());
    }
    return err.status();
}

// Concepts

// Matches any callable that can receive (int, const char*).
// clang-format off
template <typename F>
concept ErrorCallback = std::is_null_pointer_v<std::remove_cvref_t<F>>
    || std::is_same_v<std::remove_cvref_t<F>, std::nullptr_t>
    || requires(F &&func, int code, const char *msg) {
        { func(code, msg) } -> std::same_as<void>;
    };
// clang-format on

// Matches anything implicitly convertible to a C-style function pointer (ErrorCallbackT).
template <typename F>
concept LegacyErrorCallback = std::is_convertible_v<F, void (*)(int, const char *)>;

// Matches any type whose value can be returned as a status/result code.
template <typename T>
concept StatusConvertible = std::is_arithmetic_v<T> && requires(StatusCodeValue code) { static_cast<T>(code); };

// Error invocation

// Safely invoke an error callback, does nothing if callback is nullptr.
template <ErrorCallback Callback>
constexpr auto invokeError(Callback &&callback, StatusCodeValue code, std::string_view message) noexcept -> void
{
    if constexpr (std::is_null_pointer_v<std::remove_cvref_t<Callback>>)
    {
        (void)callback;
        (void)code;
        (void)message;
        return;
    }
    else
    {
        if (callback != nullptr)
        {
            const std::string term(message);
            callback(static_cast<int>(code), term.c_str());
        }
    }
}

// Fail helpers (concept-constrained)

// Report failure through callback and return the status code cast to Ret.
template <StatusConvertible Ret, ErrorCallback Callback>
constexpr auto failMsg(Callback &&callback, StatusCodeValue code, std::string_view message) -> Ret
{
    invokeError(std::forward<Callback>(callback), code, message);
    return static_cast<Ret>(code);
}

// Overload that builds the message by concatenating a prefix and a detail string.
template <StatusConvertible Ret, ErrorCallback Callback>
auto failMsg(Callback &&callback, StatusCodeValue code, std::string_view prefix, std::string_view detail) -> Ret
{
    std::string full;
    full.reserve(prefix.size() + 2 + detail.size());
    full.append(prefix);
    full.append(": ");
    full.append(detail);
    invokeError(std::forward<Callback>(callback), code, full);
    return static_cast<Ret>(code);
}

// Pipe-style error chaining

/**
 * Chain operations that return a status-code integer.
 * Stops at the first non-success result and returns it.
 *   auto result = chainStatus(
 *       [&] { return configureBaudrate(h, 9600); },
 *       [&] { return configureParity(h, 0); },
 *       [&] { return configureStopBits(h, 1); }
 *   );
 */
template <std::invocable... Fns>
requires(std::is_convertible_v<std::invoke_result_t<Fns>, int> && ...)
constexpr auto chainStatus(Fns &&...fns) -> int
{
    int result = 0;
    ((static_cast<void>(result = static_cast<int>(std::forward<Fns>(fns)())), result < 0) || ...);
    return result;
}

} // namespace cpp_core
