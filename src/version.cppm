export module cpp_core:version;

import std;
export import :version_number;

export namespace version
{
inline constexpr const char *GIT_COMMIT_HASH_SHORT = "";
inline constexpr const char *GIT_COMMIT_HASH_FULL = "";
inline constexpr const char *GIT_BRANCH = "";
inline constexpr const char *GIT_COMMIT_DATE = "";
inline constexpr const char *GIT_TAG = "";
inline constexpr const char *GIT_TAG_NO_V = "";
inline constexpr int GIT_COMMIT_COUNT = 0;
inline constexpr const char *GIT_DESCRIBE_HASH = "";
inline constexpr bool GIT_IS_DIRTY = false;
inline constexpr const char *GIT_DIRTY_SUFFIX = "";

inline std::string getVersionString()
{
    return std::string(VERSION);
}

inline std::string getFullVersionInfo()
{
    return getVersionString();
}

inline std::string buildGitDescribe()
{
    return getVersionString();
}
} // namespace version
