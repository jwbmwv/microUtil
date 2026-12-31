// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file config.hpp
/// @brief Language requirements and standard library feature detection.

#pragma once

#ifndef MICROUTIL_CONFIG_HPP
#define MICROUTIL_CONFIG_HPP

#include <version>
#if defined(_MSVC_LANG)
#define MICROUTIL_LANG _MSVC_LANG
#else
#define MICROUTIL_LANG __cplusplus
#endif
#if MICROUTIL_LANG < 202002L
#error microUtil requires C++20
#endif
#if defined(__cpp_lib_saturation_arithmetic) && __cpp_lib_saturation_arithmetic >= 202311L
#define MICROUTIL_STD_SAT 1
#else
#define MICROUTIL_STD_SAT 0
#endif
#if defined(__cpp_lib_bitops) && __cpp_lib_bitops >= 202606L
#define MICROUTIL_STD_SHIFT 1
#else
#define MICROUTIL_STD_SHIFT 0
#endif
#if defined(__cpp_lib_bitops) && __cpp_lib_bitops >= 202607L
#define MICROUTIL_STD_BIT_PERM 1
#else
#define MICROUTIL_STD_BIT_PERM 0
#endif

#endif  // MICROUTIL_CONFIG_HPP
