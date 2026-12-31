// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file version.hpp
/// @brief Compile-time library version.

#pragma once

#ifndef MICROUTIL_VERSION_HPP
#define MICROUTIL_VERSION_HPP

#include <compare>
#include <cstdint>

#define MICROUTIL_VERSION_MAJOR 1
#define MICROUTIL_VERSION_MINOR 0
#define MICROUTIL_VERSION_PATCH 0
static_assert(MICROUTIL_VERSION_MINOR < 100 && MICROUTIL_VERSION_PATCH < 100, "Version components must fit two digits");
#define MICROUTIL_VERSION_NUMBER \
    (MICROUTIL_VERSION_MAJOR * 10000UL + MICROUTIL_VERSION_MINOR * 100UL + MICROUTIL_VERSION_PATCH)
#define MICROUTIL_DETAIL_STRINGIFY_IMPL(x) #x
#define MICROUTIL_DETAIL_STRINGIFY(x) MICROUTIL_DETAIL_STRINGIFY_IMPL(x)
#define MICROUTIL_VERSION_STRING                        \
    MICROUTIL_DETAIL_STRINGIFY(MICROUTIL_VERSION_MAJOR) \
    "." MICROUTIL_DETAIL_STRINGIFY(MICROUTIL_VERSION_MINOR) "." MICROUTIL_DETAIL_STRINGIFY(MICROUTIL_VERSION_PATCH)

namespace microutil
{
/// @brief Numeric components of a semantic version.
struct semantic_version
{
    std::uint16_t major;
    std::uint16_t minor;
    std::uint16_t patch;

    constexpr auto operator<=>(const semantic_version&) const noexcept = default;

    /// @brief Encode the version for integer comparison.
    /// @pre Minor and patch are each below 100.
    /// @return Major times 10000 plus minor times 100 plus patch.
    [[nodiscard]] constexpr std::uint32_t number() const noexcept
    {
        return static_cast<std::uint32_t>((major * 10000UL) + (minor * 100UL) + patch);
    }
};

/// @brief Version information for microUtil.
struct version_info
{
    std::uint16_t major;
    std::uint16_t minor;
    std::uint16_t patch;

    [[nodiscard]] constexpr std::uint32_t number() const noexcept
    {
        return semantic_version{major, minor, patch}.number();
    }

    /// @brief Read the installed library version.
    /// @return Dotted version string with static storage duration.
    [[nodiscard]] static constexpr const char* string() noexcept { return MICROUTIL_VERSION_STRING; }
};

/// @brief Query the installed library version.
/// @return The major, minor and patch components.
[[nodiscard]] constexpr version_info version() noexcept
{
    return {MICROUTIL_VERSION_MAJOR, MICROUTIL_VERSION_MINOR, MICROUTIL_VERSION_PATCH};
}
}  // namespace microutil

#endif  // MICROUTIL_VERSION_HPP
