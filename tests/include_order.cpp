// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file include_order.cpp
/// @brief Kokkos header ordering.
#if __has_include(<experimental/mdspan>) && !__has_include(<mdspan>)
// Exercise a caller-selected upstream namespace without adding declarations to std.
#ifndef MDSPAN_IMPL_STANDARD_NAMESPACE
#define MDSPAN_IMPL_STANDARD_NAMESPACE upstream_mdspan
#endif
#include <experimental/mdspan>
#endif
#include <microutil/mdspan.hpp>
/// @brief Confirm the adapter resolves the active implementation after an upstream include.
int main()
{
    int                                                             value = 1;
    microutil::md::mdspan<int, microutil::md::extents<unsigned, 1>> view(&value);
    return (view.data_handle() == &value) ? 0 : 1;
}
