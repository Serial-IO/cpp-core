import std;
import cpp_core;

static_assert(cpp_core::StatusCode::kSuccess == 0);
static_assert(cpp_core::StatusCode::isSuccess(cpp_core::StatusCode::kSuccess));
static_assert(!cpp_core::StatusCode::isError(cpp_core::StatusCode::kSuccess));
static_assert(cpp_core::StatusCode::isError(cpp_core::StatusCode::Configuration::kSetBaudrateError));

static_assert(cpp_core::StatusCode::Configuration::kSetBaudrateError.category() == "Configuration");
static_assert(cpp_core::StatusCode::Configuration::kSetBaudrateError == -100);
static_assert(cpp_core::StatusCode::Configuration::kSetDataBitsError == -101);
static_assert(cpp_core::StatusCode::Configuration::kSetParityError == -102);
static_assert(cpp_core::StatusCode::Configuration::kSetStopBitsError == -103);
static_assert(cpp_core::StatusCode::Configuration::kSetFlowControlError == -104);
static_assert(cpp_core::StatusCode::Configuration::kSetTimeoutError == -105);

static_assert(cpp_core::StatusCode::Connection::kNotFoundError.category() == "Connection");
static_assert(cpp_core::StatusCode::Connection::kNotFoundError == -200);
static_assert(cpp_core::StatusCode::Connection::kInvalidHandleError == -201);
static_assert(cpp_core::StatusCode::Connection::kCloseHandleError == -202);

static_assert(cpp_core::StatusCode::Io::kReadError.category() == "Io");
static_assert(cpp_core::StatusCode::Io::kReadError == -300);
static_assert(cpp_core::StatusCode::Io::kWriteError == -301);
static_assert(cpp_core::StatusCode::Io::kAbortReadError == -302);
static_assert(cpp_core::StatusCode::Io::kAbortWriteError == -303);
static_assert(cpp_core::StatusCode::Io::kBufferError == -304);
static_assert(cpp_core::StatusCode::Io::kClearBufferInError == -305);
static_assert(cpp_core::StatusCode::Io::kClearBufferOutError == -306);

static_assert(cpp_core::StatusCode::Control::kSetDtrError.category() == "Control");
static_assert(cpp_core::StatusCode::Control::kSetDtrError == -400);
static_assert(cpp_core::StatusCode::Control::kSetRtsError == -401);
static_assert(cpp_core::StatusCode::Control::kGetModemStatusError == -402);
static_assert(cpp_core::StatusCode::Control::kSendBreakError == -403);
static_assert(cpp_core::StatusCode::Control::kGetStateError == -404);
static_assert(cpp_core::StatusCode::Control::kSetStateError == -405);

static_assert(cpp_core::StatusCode::Monitor::kMonitorError.category() == "Monitor");
static_assert(cpp_core::StatusCode::Monitor::kMonitorError == -500);

static_assert(cpp_core::StatusCode::belongsTo<cpp_core::StatusCode::Configuration>(
    cpp_core::StatusCode::Configuration::kSetBaudrateError));
static_assert(
    !cpp_core::StatusCode::belongsTo<cpp_core::StatusCode::Io>(cpp_core::StatusCode::Configuration::kSetBaudrateError));

int main()
{
}
