// SPDX-FileCopyrightText: 2026 James Baldwin
// SPDX-License-Identifier: Apache-2.0

/// @file backends.cpp
/// @brief ETL and MDSpan integration tests.

#if TEST_ETL
#include <microutil/etl.hpp>
static_assert(sizeof(microutil::smallest_uint_t<256>) == 2);
static_assert(sizeof(microutil::smallest_int_t<-129, 100>) == 2);
static_assert(sizeof(microutil::uint_for_bits_t<12>) == 2);
static_assert(sizeof(microutil::index_type_t<256>) == 1);
#endif
#if TEST_MDSPAN
#include <microutil/mdspan.hpp>
#include <cstddef>
#endif
/// @brief Run the host checks.
/// @return Zero on success, otherwise a failing check identifier.
int main()
{
#if TEST_ETL
    microutil::embedded_expected<int, int> x(7);
    if (!x || *x != 7)
    {
        return 1;
    }
#endif
#if TEST_MDSPAN
    int values[6]{0, 1, 2, 3, 4, 5};
    using E = microutil::md::extents<std::size_t, 2, 3>;
    microutil::md::mdspan<int, E> matrix(values);
#if (defined(__cpp_lib_mdspan) && __cpp_lib_mdspan >= 202207L) || MDSPAN_USE_BRACKET_OPERATOR
    if (matrix[1, 2] != 5)
    {
        return 2;
    }
#else
    if (matrix(1, 2) != 5)
    {
        return 2;
    }
#endif
#endif
    return 0;
}
