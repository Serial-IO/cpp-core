export module cpp_core:serial_types;

import std;
import :result;
import :status;

export namespace cpp_core
{

// Phantom-tagged strong type. Prevents mixing up baudrate, timeout, etc.
template <typename Tag, std::integral Underlying = int> struct StrongInt
{
    using TagType = Tag;
    using ValueType = Underlying;

    Underlying value{};

    constexpr StrongInt() noexcept = default;

    constexpr explicit StrongInt(Underlying val) noexcept : value(val)
    {
    }

    [[nodiscard]] constexpr auto get() const noexcept -> Underlying
    {
        return value;
    }

    constexpr auto operator+=(StrongInt other) noexcept -> StrongInt &
    {
        value += other.value;
        return *this;
    }

    constexpr auto operator-=(StrongInt other) noexcept -> StrongInt &
    {
        value -= other.value;
        return *this;
    }

    [[nodiscard]] friend constexpr auto operator+(StrongInt lhs, StrongInt rhs) noexcept -> StrongInt
    {
        lhs += rhs;
        return lhs;
    }

    [[nodiscard]] friend constexpr auto operator-(StrongInt lhs, StrongInt rhs) noexcept -> StrongInt
    {
        lhs -= rhs;
        return lhs;
    }

    [[nodiscard]] constexpr auto operator<=>(const StrongInt &) const noexcept = default;

    [[nodiscard]] constexpr explicit operator Underlying() const noexcept
    {
        return value;
    }
};

struct BaudrateTag
{
};
struct TimeoutMsTag
{
};
struct MultiplierTag
{
};

using Baudrate = StrongInt<BaudrateTag>;
using TimeoutMs = StrongInt<TimeoutMsTag>;
using Multiplier = StrongInt<MultiplierTag>;

/**
 * Number of data bits contained in each serial frame.
 */
enum class DataBits : int
{
    kFive = 5,  ///< Use five data bits.
    kSix = 6,   ///< Use six data bits.
    kSeven = 7, ///< Use seven data bits.
    kEight = 8, ///< Use eight data bits.
};

/**
 * Parity mode used for serial communication.
 */
enum class Parity : int
{
    kNone = 0, ///< Disable parity checking and generation.
    kEven = 1, ///< Use even parity.
    kOdd = 2,  ///< Use odd parity.
};

/**
 * Number of stop bits appended to each serial frame.
 */
enum class StopBits : int
{
    kOne = 0, ///< Use one stop bit.
    kTwo = 2, ///< Use two stop bits.
};

/**
 * Flow-control mode used by the serial port.
 */
enum class FlowControl : int
{
    kNone = 0,    ///< Disable flow control.
    kRtsCts = 1,  ///< Use hardware RTS/CTS flow control.
    kXonXoff = 2, ///< Use software XON/XOFF flow control.
};

/**
 * Port lifecycle event reported by serialSetEventCallback().
 */
enum class PortEvent : int
{
    kDetached = 0, ///< A serial port was removed from the system.
    kAttached = 1, ///< A serial port became available.
};

template <typename Enum>
requires std::is_enum_v<Enum>
[[nodiscard]] constexpr auto toInt(Enum value) noexcept -> int
{
    return std::to_underlying(value);
}

} // namespace cpp_core

namespace cpp_core
{

// Compile-time validation

namespace detail
{

constexpr auto validateBaudrate(int baud) -> bool
{
    return baud >= 300;
}

constexpr auto validateDataBits(DataBits bits) -> bool
{
    return bits == DataBits::kFive || bits == DataBits::kSix || bits == DataBits::kSeven || bits == DataBits::kEight;
}

constexpr auto validateParity(Parity parity) -> bool
{
    return parity == Parity::kNone || parity == Parity::kEven || parity == Parity::kOdd;
}

constexpr auto validateStopBits(StopBits stop_bits) -> bool
{
    return stop_bits == StopBits::kOne || stop_bits == StopBits::kTwo;
}

constexpr auto validateFlowControl(FlowControl flow_mode) -> bool
{
    return flow_mode == FlowControl::kNone || flow_mode == FlowControl::kRtsCts || flow_mode == FlowControl::kXonXoff;
}

constexpr auto validateTimeout(int timeout_ms, int multiplier) -> bool
{
    return timeout_ms >= 0 && multiplier >= 0 &&
           (timeout_ms == 0 || multiplier <= std::numeric_limits<int>::max() / timeout_ms);
}

} // namespace detail

} // namespace cpp_core

export namespace cpp_core
{

/**
 * Compile-time validated serial configuration.
 * Invalid configs are rejected at compile time - no runtime overhead.
 *   constexpr auto kCfg =
 *       SerialConfig::make<9600, DataBits::kEight, Parity::kNone, StopBits::kOne, FlowControl::kNone>();
 */
struct SerialConfig
{
    int baudrate;          ///< Baud rate in bit/s (>= 300).
    DataBits data_bits;    ///< Number of data bits.
    Parity parity;         ///< Parity mode.
    StopBits stop_bits;    ///< Stop-bit mode.
    FlowControl flow_mode; ///< None, hardware RTS/CTS, or software XON/XOFF flow control.

    template <int Baud, DataBits D, Parity P = Parity::kNone, StopBits S = StopBits::kOne,
              FlowControl F = FlowControl::kNone>
    static consteval auto make() -> SerialConfig
    {
        static_assert(detail::validateBaudrate(Baud), "Baudrate must be >= 300");
        static_assert(detail::validateDataBits(D), "DataBits must be 5-8");
        static_assert(detail::validateParity(P), "Parity must be none, even, or odd");
        static_assert(detail::validateStopBits(S), "StopBits must be one or two");
        static_assert(detail::validateFlowControl(F), "FlowControl must be none, RTS/CTS, or XON/XOFF");

        return SerialConfig{
            .baudrate = Baud,
            .data_bits = D,
            .parity = P,
            .stop_bits = S,
            .flow_mode = F,
        };
    }

    [[nodiscard]] static constexpr auto tryMake(Baudrate baud, DataBits data_bits, Parity parity = Parity::kNone,
                                                StopBits stop_bits = StopBits::kOne,
                                                FlowControl flow_mode = FlowControl::kNone) -> Result<SerialConfig>
    {
        return tryMake(baud.get(), data_bits, parity, stop_bits, flow_mode);
    }

    [[nodiscard]] static constexpr auto tryMake(int baud, DataBits data_bits, Parity parity = Parity::kNone,
                                                StopBits stop_bits = StopBits::kOne,
                                                FlowControl flow_mode = FlowControl::kNone) -> Result<SerialConfig>
    {
        if (!detail::validateBaudrate(baud))
        {
            return fail<SerialConfig>(StatusCode::Configuration::kSetBaudrateError);
        }
        if (!detail::validateDataBits(data_bits))
        {
            return fail<SerialConfig>(StatusCode::Configuration::kSetDataBitsError);
        }
        if (!detail::validateParity(parity))
        {
            return fail<SerialConfig>(StatusCode::Configuration::kSetParityError);
        }
        if (!detail::validateStopBits(stop_bits))
        {
            return fail<SerialConfig>(StatusCode::Configuration::kSetStopBitsError);
        }
        if (!detail::validateFlowControl(flow_mode))
        {
            return fail<SerialConfig>(StatusCode::Configuration::kSetFlowControlError);
        }
        return ok(SerialConfig{
            .baudrate = baud,
            .data_bits = data_bits,
            .parity = parity,
            .stop_bits = stop_bits,
            .flow_mode = flow_mode,
        });
    }

    [[nodiscard]] constexpr auto isValid() const noexcept -> bool
    {
        return detail::validateBaudrate(baudrate) && detail::validateDataBits(data_bits) &&
               detail::validateParity(parity) && detail::validateStopBits(stop_bits) &&
               detail::validateFlowControl(flow_mode);
    }

    [[nodiscard]] constexpr auto baudrateValue() const noexcept -> Baudrate
    {
        return Baudrate{baudrate};
    }

    [[nodiscard]] constexpr auto dataBitsValue() const noexcept -> DataBits
    {
        return data_bits;
    }

    [[nodiscard]] constexpr auto parityInt() const noexcept -> int
    {
        return toInt(parity);
    }

    [[nodiscard]] constexpr auto stopBitsInt() const noexcept -> int
    {
        return toInt(stop_bits);
    }

    [[nodiscard]] constexpr auto flowModeInt() const noexcept -> int
    {
        return toInt(flow_mode);
    }

    [[nodiscard]] constexpr auto withBaudrate(Baudrate baud) const -> Result<SerialConfig>
    {
        return tryMake(baud, dataBitsValue(), parity, stop_bits, flow_mode);
    }

    [[nodiscard]] constexpr auto withDataBits(DataBits bits) const -> Result<SerialConfig>
    {
        return tryMake(baudrateValue(), bits, parity, stop_bits, flow_mode);
    }

    [[nodiscard]] constexpr auto withParity(Parity new_parity) const -> Result<SerialConfig>
    {
        return tryMake(baudrateValue(), dataBitsValue(), new_parity, stop_bits, flow_mode);
    }

    [[nodiscard]] constexpr auto withStopBits(StopBits new_stop_bits) const -> Result<SerialConfig>
    {
        return tryMake(baudrateValue(), dataBitsValue(), parity, new_stop_bits, flow_mode);
    }

    [[nodiscard]] constexpr auto withFlowMode(FlowControl new_flow_mode) const -> Result<SerialConfig>
    {
        return tryMake(baudrateValue(), dataBitsValue(), parity, stop_bits, new_flow_mode);
    }

    [[nodiscard]] constexpr auto operator<=>(const SerialConfig &) const noexcept = default;
};

/**
 * Timeout configuration shared by serial read and write operations.
 * The base timeout applies to the first byte; subsequent bytes use
 * `timeout_ms * multiplier`.
 */
struct SerialTimeoutConfig
{
    int timeout_ms; ///< Base timeout per byte in milliseconds.
    int multiplier; ///< Factor applied to the timeout after the first byte.

    template <int TimeoutMsVal, int MultiplierVal> static consteval auto make() -> SerialTimeoutConfig
    {
        static_assert(detail::validateTimeout(TimeoutMsVal, MultiplierVal),
                      "Timeout and multiplier must be non-negative and their product must fit into int");
        return SerialTimeoutConfig{
            .timeout_ms = TimeoutMsVal,
            .multiplier = MultiplierVal,
        };
    }

    [[nodiscard]] static constexpr auto tryMake(TimeoutMs timeout, Multiplier timeout_multiplier)
        -> Result<SerialTimeoutConfig>
    {
        return tryMake(timeout.get(), timeout_multiplier.get());
    }

    [[nodiscard]] static constexpr auto tryMake(int timeout, int timeout_multiplier) -> Result<SerialTimeoutConfig>
    {
        if (!detail::validateTimeout(timeout, timeout_multiplier))
        {
            return fail<SerialTimeoutConfig>(StatusCode::Configuration::kSetTimeoutError);
        }
        return ok(SerialTimeoutConfig{
            .timeout_ms = timeout,
            .multiplier = timeout_multiplier,
        });
    }

    [[nodiscard]] constexpr auto isValid() const noexcept -> bool
    {
        return detail::validateTimeout(timeout_ms, multiplier);
    }

    [[nodiscard]] constexpr auto timeoutValue() const noexcept -> TimeoutMs
    {
        return TimeoutMs{timeout_ms};
    }

    [[nodiscard]] constexpr auto multiplierValue() const noexcept -> Multiplier
    {
        return Multiplier{multiplier};
    }

    [[nodiscard]] constexpr auto operator<=>(const SerialTimeoutConfig &) const noexcept = default;
};

// Concepts for serial port operations

// clang-format off

// A type that behaves like a native handle (int fd or HANDLE).
template <typename H>
concept NativeHandle = (std::is_integral_v<H> || std::is_pointer_v<H>)
    && !std::is_same_v<H, bool>;

// A type that can serve as a mutable byte buffer for read operations.
template <typename B>
concept ByteBuffer = requires(B buf) {
    { buf.data() } -> std::convertible_to<std::uint8_t *>;
    { buf.size() } -> std::convertible_to<std::size_t>;
};

// Read-only byte source for write operations.
template <typename B>
concept ConstByteBuffer = requires(const B buf) {
    { buf.data() } -> std::convertible_to<const std::uint8_t *>;
    { buf.size() } -> std::convertible_to<std::size_t>;
};

// clang-format on

/**
 * Shared handle validation for both platforms.
 * The C API passes handles as std::int64_t; internally they must fit into int (Linux fd)
 * or std::intptr_t (Windows HANDLE). This helper checks the common constraints.
 */
template <StatusConvertible Ret, ErrorCallback Callback>
constexpr auto validateHandle(std::int64_t handle, Callback &&error_callback) -> Ret
{
    if (handle <= 0 || handle > std::numeric_limits<int>::max())
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Connection::kInvalidHandleError),
                            "Invalid handle");
    }
    return static_cast<Ret>(StatusCode::kSuccess);
}

/**
 * Shared parameter validation for serialOpen.
 * Returns kSuccess (0) if all params are valid, or the appropriate negative error code.
 */
template <StatusConvertible Ret, ErrorCallback Callback>
constexpr auto validateOpenParams(const char *port, const SerialConfig *config, Callback &&error_callback) -> Ret
{
    if (port == nullptr)
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Connection::kNotFoundError),
                            "Port parameter is nullptr");
    }
    if (config == nullptr)
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Control::kSetStateError),
                            "Config parameter is nullptr");
    }
    if (!detail::validateBaudrate(config->baudrate))
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Configuration::kSetBaudrateError),
                            "Invalid baudrate: must be >= 300");
    }
    if (!detail::validateDataBits(config->data_bits))
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Configuration::kSetDataBitsError),
                            "Invalid data bits: must be 5-8");
    }
    if (!detail::validateParity(config->parity))
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Configuration::kSetParityError),
                            "Invalid parity mode");
    }
    if (!detail::validateStopBits(config->stop_bits))
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Configuration::kSetStopBitsError),
                            "Invalid stop bits mode");
    }
    if (!detail::validateFlowControl(config->flow_mode))
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Configuration::kSetFlowControlError),
                            "Invalid flow-control mode");
    }
    return static_cast<Ret>(StatusCode::kSuccess);
}

/**
 * Shared timeout validation for serial read and write operations.
 */
template <StatusConvertible Ret, ErrorCallback Callback>
constexpr auto validateTimeoutConfig(const SerialTimeoutConfig *config, Callback &&error_callback) -> Ret
{
    if (config == nullptr)
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Configuration::kSetTimeoutError),
                            "Timeout config parameter is nullptr");
    }
    if (!config->isValid())
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Configuration::kSetTimeoutError),
                            "Timeout and multiplier must be non-negative and their product must fit into int");
    }
    return static_cast<Ret>(StatusCode::kSuccess);
}

// Validate buffer + size for read/write calls.
template <StatusConvertible Ret, ErrorCallback Callback>
constexpr auto validateBuffer(const std::uint8_t *buffer, int buffer_size, Callback &&error_callback) -> Ret
{
    if (buffer == nullptr || buffer_size <= 0)
    {
        return failMsg<Ret>(std::forward<Callback>(error_callback),
                            static_cast<StatusCodeValue>(StatusCode::Io::kBufferError),
                            "Invalid buffer or buffer_size");
    }
    return static_cast<Ret>(StatusCode::kSuccess);
}

// Clamp timeout to non-negative.
constexpr auto clampTimeout(int timeout_ms) -> int
{
    return timeout_ms < 0 ? 0 : timeout_ms;
}

} // namespace cpp_core
