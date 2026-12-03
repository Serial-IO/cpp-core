# C++ Core

`cpp-core` is the **API and ABI contract** shared by the Serial-IO platform bindings. The `cpp_core` C++ module exports the serial interface, the status-code model, version metadata, and C++ helpers.

The platform repositories build the shared libraries that implement this contract.

- [cpp-bindings-linux](https://github.com/Serial-IO/cpp-bindings-linux)
- [cpp-bindings-windows](https://github.com/Serial-IO/cpp-bindings-windows)

## Status

- Build tool is mcpp `2026.11.22.1` or later. CI uses that exact release.
- The pinned compiler is GCC `16.2.0` with libstdc++ in C++26 mode on Linux and MinGW. `-freflection` enables `std::meta` in both the project and the standard-library module.
- Platform bindings that use the CMake target or include paths from the previous API line should pin `v3.0.0` until their build migrates.

## What It Provides

- C++ module exports with unmangled C linkage for the serial functions
- `std::expected`-based error propagation, strongly typed configuration values, and compile-time reflection helpers
- Version constants generated from the package manifest

## Repository Layout

- `src/cpp_core.cppm` exports the public partitions.
- `src/interface/` contains one module partition per C ABI function. `src/serial.cppm` re-exports those partitions.
- `tests/downstream` is a standalone consumer project.

## Quick Start

Pin the release in the consuming project's `mcpp.toml`.

```toml
[package]
name = "my-binding"
version = "0.1.0"
standard = "c++26"

[toolchain]
default = "gcc@16.2.0"

[build]
dialect_cxxflags = ["-freflection"]

[dependencies.serial-io]
cpp-core = { git = "https://github.com/Serial-IO/cpp-core.git", tag = "v4.0.0" }
```

Import the contract in C++ translation units. Import `std` where the source uses standard-library names.

```cpp
import std;
import cpp_core;

// Package metadata is available directly from the module.
cpp_core::Meta metadata{};
std::string api_version = metadata.version_string;
```

Calling `meta(&metadata)` obtains metadata from a linked platform library.

## Building This Repository

Install the pinned [mcpp release](https://github.com/mcpp-community/mcpp/releases/tag/v2026.11.22.1). mcpp resolves the pinned GCC toolchain when it builds the project.

```sh
mcpp build
mcpp test --profile check
mcpp test --target x86_64-windows-gnu --no-run --profile check
```

Run `mcpp build --configure-only` to refresh `compile_commands.json` for the editor.

## ABI Surface

The module declarations use unmangled C linkage. Functions return a status code, a value or negative status, or an opaque handle or negative status. Platform implementations supply matching `extern "C"` definitions. On Windows, mark the definitions for DLL export with `__declspec(dllexport)` or a linker export list.

Example:

```cpp
extern "C" auto serialOpen(
    const char *port,
    const cpp_core::SerialConfig *config,
    ErrorCallbackT error_callback = nullptr
) -> std::intptr_t;
```

Line settings and per-operation timeout settings use explicit configuration
structures. `flow_mode` is applied as part of `serialOpen` together with the
other line settings:

```cpp
constexpr auto serial_config = cpp_core::SerialConfig::make<
    115'200,
    cpp_core::DataBits::kEight,
    cpp_core::Parity::kNone,
    cpp_core::StopBits::kOne,
    cpp_core::FlowControl::kRtsCts>();
constexpr auto timeout_config = cpp_core::SerialTimeoutConfig::make<50, 1>();

const auto handle = serialOpen(port, &serial_config);
const auto bytes_read = serialRead(handle, buffer, buffer_size, &timeout_config);
```

This model keeps the ABI easy to consume from TypeScript hosts, Rust, Python, or other FFI hosts without requiring C++ runtime coupling.

For C++ callers, the helper surface includes:

- `Result<T>`, `Status`, and `forwardUnexpected(...)`, plus the native `std::expected` monadic operations
- `onScopeExit(...)`, `onScopeFail(...)`, `onScopeSuccess(...)`, and `defer(...)`
- Strong integral wrappers, enum conversion helpers, and typed line and timeout configuration
- C++26 reflection helpers for enumerator and public-field counts and names

## Versioning

The package version comes from `mcpp.toml`. When changing it, run `python3 scripts/generate_version.py` with Python 3.11 or later and commit `src/version_number.cppm` with the manifest. Git checkouts and source archives ship the same generated version partition. Tags use the `v<version>` format.

The `version` namespace and a default-constructed `cpp_core::Meta` expose this version. The Git-related strings in package metadata are empty, and the commit distance and dirty flag are zero. The exported `meta(cpp_core::Meta *out)` function is supplied by the platform library.

## Relationship to Platform Repositories

`cpp-core` defines the contract. The platform repositories implement it.

- `cpp-bindings-linux` provides the Linux shared library implementation
- `cpp-bindings-windows` provides the Windows DLL implementation
- macOS bindings are not part of the supported line yet

Keeping the contract and version surface here avoids ABI drift between platforms and keeps the shared API aligned with the actual exported implementation.

## License

See [LICENSE](LICENSE).
