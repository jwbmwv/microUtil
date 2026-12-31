// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file mdspan.hpp
/// @brief Native or Kokkos multidimensional views.

#pragma once

#ifndef MICROUTIL_MDSPAN_HPP
#define MICROUTIL_MDSPAN_HPP

#include "config.hpp"
#if defined(__has_include)
#if __has_include(<mdspan>)
#include <mdspan>
#endif
#endif
#if defined(__cpp_lib_mdspan) && __cpp_lib_mdspan >= 202207L
namespace microutil::md
{
using std::default_accessor;
using std::dextents;
using std::extents;
using std::layout_left;
using std::layout_right;
using std::layout_stride;
using std::mdspan;
inline constexpr bool native = true;
}  // namespace microutil::md
#else
#include <mdspan/mdspan.hpp>
// Honor the upstream namespace selected by the first Kokkos header.
namespace microutil::md
{
using ::MDSPAN_IMPL_STANDARD_NAMESPACE::default_accessor;
using ::MDSPAN_IMPL_STANDARD_NAMESPACE::dextents;
using ::MDSPAN_IMPL_STANDARD_NAMESPACE::extents;
using ::MDSPAN_IMPL_STANDARD_NAMESPACE::layout_left;
using ::MDSPAN_IMPL_STANDARD_NAMESPACE::layout_right;
using ::MDSPAN_IMPL_STANDARD_NAMESPACE::layout_stride;
using ::MDSPAN_IMPL_STANDARD_NAMESPACE::mdspan;
inline constexpr bool native = false;
}  // namespace microutil::md
#endif
// Kokkos indexing syntax depends on the configured language features.

#endif  // MICROUTIL_MDSPAN_HPP
