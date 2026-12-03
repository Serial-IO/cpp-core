import std;
import cpp_core;

namespace cpp_core::tests::strong_types
{

static_assert(Baudrate{}.get() == 0);
static_assert((Baudrate{9'600} + Baudrate{115'200}).get() == 124'800);
static_assert(toInt(DataBits::kEight) == 8);
static_assert(toInt(Parity::kOdd) == 2);
static_assert(toInt(StopBits::kTwo) == 2);
static_assert(toInt(FlowControl::kXonXoff) == 2);
static_assert(toInt(PortEvent::kAttached) == 1);

} // namespace cpp_core::tests::strong_types

int main()
{
}
