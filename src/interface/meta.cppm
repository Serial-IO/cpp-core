export module cpp_core:meta;

import :version;

export namespace cpp_core
{
/**
 * Version metadata for a cpp_core-based library. Default values describe the core package.
 */
struct Meta
{
    int major = version::MAJOR;                        ///< Semantic-version major component.
    int minor = version::MINOR;                        ///< Semantic-version minor component.
    int patch = version::PATCH;                        ///< Semantic-version patch component.
    int commits_since_tag = version::GIT_COMMIT_COUNT; ///< Reserved Git commit distance, set to 0 for package builds.
    int is_dirty = version::GIT_IS_DIRTY ? 1 : 0;      ///< Reserved Git dirty flag, set to 0 for package builds.

    const char *version_string = version::VERSION;              ///< Version string from the package manifest.
    const char *prerelease = version::PRERELEASE;               ///< Prerelease identifier, or an empty string.
    const char *prerelease_type = version::PRERELEASE_TYPE;     ///< Prerelease kind such as `alpha` or `rc`.
    const char *prerelease_number = version::PRERELEASE_NUMBER; ///< Prerelease number, or an empty string.

    // Git provenance fields have empty defaults in the module package.
    const char *git_tag = version::GIT_TAG;                             ///< Closest Git tag.
    const char *git_describe_hash = version::GIT_DESCRIBE_HASH;         ///< Hash reported by Git describe.
    const char *git_commit_hash_short = version::GIT_COMMIT_HASH_SHORT; ///< Abbreviated commit hash.
    const char *git_commit_hash_full = version::GIT_COMMIT_HASH_FULL;   ///< Full commit hash.
    const char *git_commit_date = version::GIT_COMMIT_DATE;             ///< Commit timestamp with timezone.
    const char *git_branch = version::GIT_BRANCH;                       ///< Branch used for the build.
    const char *git_dirty_suffix = version::GIT_DIRTY_SUFFIX;           ///< Git dirty suffix.
};
} // namespace cpp_core

#pragma GCC visibility push(default)

/**
 * @brief Copy metadata for the loaded library.
 *
 * @param[out] out Structure receiving the metadata. Passing `nullptr` is a no-op.
 */
export extern "C" void meta(cpp_core::Meta *out);

#pragma GCC visibility pop
