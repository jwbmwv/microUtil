// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file etl.hpp
/// @brief ETL expected type aliases.

#pragma once

#ifndef MICROUTIL_ETL_HPP
#define MICROUTIL_ETL_HPP

#include <etl/expected.h>
#include <etl/smallest.h>
#include <cstdint>
#include <type_traits>
#include <etl/span.h>
#include <etl/inplace_function.h>
#include <etl/ranges.h>
// ETL types are deliberately exposed in their original namespace.
// Do not alias etl::expected as std::expected: these are different types.
namespace microutil
{
template<class T, class E>
using embedded_expected = etl::expected<T, E>;
template<class E>
using embedded_unexpected = etl::unexpected<E>;
/// @brief Smallest ETL unsigned type holding Max.
template<std::uintmax_t Max>
using smallest_uint_t = etl::smallest_uint_for_value_t<Max>;
/// @brief Smallest ETL signed type holding both inclusive endpoints.
template<std::intmax_t Min, std::intmax_t Max>
    requires(Min <= Max)
using smallest_int_t =
    std::conditional_t<(sizeof(etl::smallest_int_for_value_t<Min>) > sizeof(etl::smallest_int_for_value_t<Max>)),
                       etl::smallest_int_for_value_t<Min>, etl::smallest_int_for_value_t<Max>>;
/// @brief ETL storage for one through 64 bits.
template<unsigned Bits>
    requires(Bits > 0 && Bits <= 64)
using uint_for_bits_t = etl::smallest_uint_for_bits_t<Bits>;
/// @brief Smallest index for slots zero through Capacity minus one.
template<std::uintmax_t Capacity>
    requires(Capacity > 0)
using index_type_t = smallest_uint_t<Capacity - 1>;
}  // namespace microutil

#endif  // MICROUTIL_ETL_HPP
