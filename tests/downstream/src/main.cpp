import std;
import cpp_core;

using MetaFn = void (*)(cpp_core::Meta *);
using OpenFn = std::intptr_t (*)(const char *, const cpp_core::SerialConfig *, ErrorCallbackT);
using BytesWaitingFn = int (*)(std::int64_t, ErrorCallbackT);

static_assert(std::is_same_v<decltype(&meta), MetaFn>);
static_assert(std::is_same_v<decltype(&serialOpen), OpenFn>);
static_assert(std::is_same_v<decltype(&serialInBytesWaiting), BytesWaitingFn>);
static_assert(cpp_core::reflection::enumeratorName<cpp_core::DataBits, 3>() == "kEight");
static_assert(cpp_core::reflection::publicFieldCount<cpp_core::Meta>() == 16);

int main(int argc, char **argv)
{
    if (argc != 2)
    {
        std::cerr << "Expected the package version as the sole argument\n";
        return 1;
    }

    const std::string_view package_version{argv[1]};
    const std::string expected = std::string("v") + argv[1];
    cpp_core::Meta metadata{};
    metadata.major = -1;
    meta(&metadata);

    const std::string numeric =
        std::to_string(metadata.major) + '.' + std::to_string(metadata.minor) + '.' + std::to_string(metadata.patch);
    if (std::string_view(metadata.version_string) != expected || version::getVersionString() != expected ||
        version::getFullVersionInfo() != expected || version::buildGitDescribe() != expected ||
        package_version.substr(0, package_version.find_first_of("-+")) != numeric)
    {
        std::cerr << "Unexpected package version " << metadata.version_string << '\n';
        return 1;
    }

    if (metadata.commits_since_tag != 0 || metadata.is_dirty != 0 || *metadata.git_tag || *metadata.git_describe_hash ||
        *metadata.git_commit_hash_short || *metadata.git_commit_hash_full || *metadata.git_commit_date ||
        *metadata.git_branch || *metadata.git_dirty_suffix)
    {
        std::cerr << "Expected package metadata without Git provenance\n";
        return 1;
    }

    constexpr auto config = cpp_core::SerialConfig::make<115'200, cpp_core::DataBits::kEight>();
    const auto handle = serialOpen("test-port", &config);
    if (handle != 42 || serialInBytesWaiting(handle) != 7)
    {
        std::cerr << "Serial ABI stubs returned unexpected values\n";
        return 1;
    }
}
