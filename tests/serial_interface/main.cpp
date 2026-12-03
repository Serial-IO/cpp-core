import std;
import cpp_core;

namespace cpp_core::tests::serial_interface
{

using MetaFn = void (*)(Meta *);
using WaitForDrainFn = int (*)(std::int64_t, ErrorCallbackT);
using OpenFn = std::intptr_t (*)(const char *, const SerialConfig *, ErrorCallbackT);
using ReadFn = int (*)(std::int64_t, std::uint8_t *, int, const SerialTimeoutConfig *, ErrorCallbackT);
using ReadUntilSequenceFn = int (*)(std::int64_t, std::uint8_t *, int, const SerialTimeoutConfig *,
                                    const std::uint8_t *, int, ErrorCallbackT);
using WriteFn = int (*)(std::int64_t, const std::uint8_t *, int, const SerialTimeoutConfig *, ErrorCallbackT);
using GetDataBitsFn = DataBits (*)(std::int64_t, ErrorCallbackT);
using GetParityFn = Parity (*)(std::int64_t, ErrorCallbackT);
using GetStopBitsFn = StopBits (*)(std::int64_t, ErrorCallbackT);
using GetFlowControlFn = FlowControl (*)(std::int64_t, ErrorCallbackT);
using SetDataBitsFn = int (*)(std::int64_t, DataBits, ErrorCallbackT);
using SetParityFn = int (*)(std::int64_t, Parity, ErrorCallbackT);
using SetStopBitsFn = int (*)(std::int64_t, StopBits, ErrorCallbackT);
using SetFlowControlFn = int (*)(std::int64_t, FlowControl, ErrorCallbackT);
using EventCallback = void (*)(PortEvent, const char *);
using SetEventCallbackFn = int (*)(EventCallback, ErrorCallbackT);

static_assert(std::is_same_v<decltype(&::meta), MetaFn>);
static_assert(std::is_same_v<decltype(&::serialWaitForDrain), WaitForDrainFn>);
static_assert(std::is_same_v<decltype(&::serialOpen), OpenFn>);
static_assert(std::is_same_v<decltype(&::serialRead), ReadFn>);
static_assert(std::is_same_v<decltype(&::serialReadUntilSequence), ReadUntilSequenceFn>);
static_assert(std::is_same_v<decltype(&::serialWrite), WriteFn>);
static_assert(std::is_same_v<decltype(&::serialGetDataBits), GetDataBitsFn>);
static_assert(std::is_same_v<decltype(&::serialGetParity), GetParityFn>);
static_assert(std::is_same_v<decltype(&::serialGetStopBits), GetStopBitsFn>);
static_assert(std::is_same_v<decltype(&::serialGetFlowControl), GetFlowControlFn>);
static_assert(std::is_same_v<decltype(&::serialSetDataBits), SetDataBitsFn>);
static_assert(std::is_same_v<decltype(&::serialSetParity), SetParityFn>);
static_assert(std::is_same_v<decltype(&::serialSetStopBits), SetStopBitsFn>);
static_assert(std::is_same_v<decltype(&::serialSetFlowControl), SetFlowControlFn>);
static_assert(std::is_same_v<decltype(&::serialSetEventCallback), SetEventCallbackFn>);

static_assert(std::is_standard_layout_v<Meta>);
static_assert(std::is_trivially_copyable_v<Meta>);
constexpr Meta kMeta{};
static_assert(kMeta.commits_since_tag >= 0);
static_assert(kMeta.is_dirty == 0 || kMeta.is_dirty == 1);
static_assert(std::is_standard_layout_v<SerialConfig>);
static_assert(std::is_trivially_copyable_v<SerialConfig>);
static_assert(sizeof(SerialConfig) == 5 * sizeof(int));
static_assert(std::is_standard_layout_v<SerialTimeoutConfig>);
static_assert(std::is_trivially_copyable_v<SerialTimeoutConfig>);
static_assert(sizeof(SerialTimeoutConfig) == 2 * sizeof(int));
static_assert(ByteBuffer<std::array<std::uint8_t, 8>>);
static_assert(ConstByteBuffer<std::array<std::uint8_t, 8>>);
static_assert(!ByteBuffer<std::array<char, 8>>);
static_assert(!ConstByteBuffer<std::array<char, 8>>);

inline constexpr char kPort[] = "/dev/ttyUSB0";
constexpr auto kSerialConfig = SerialConfig::make<115'200, DataBits::kEight>();
constexpr auto kTimeoutConfig = SerialTimeoutConfig::make<50, 1>();
inline constexpr std::uint8_t kByte{};

static_assert(validateOpenParams<int>(kPort, &kSerialConfig, nullptr) == StatusCode::kSuccess);
static_assert(validateOpenParams<int>(kPort, nullptr, nullptr) == StatusCode::Control::kSetStateError);
static_assert(validateTimeoutConfig<int>(&kTimeoutConfig, nullptr) == StatusCode::kSuccess);
static_assert(validateTimeoutConfig<int>(nullptr, nullptr) == StatusCode::Configuration::kSetTimeoutError);
static_assert(validateBuffer<int>(&kByte, 1, nullptr) == StatusCode::kSuccess);

} // namespace cpp_core::tests::serial_interface

int main()
{
}
