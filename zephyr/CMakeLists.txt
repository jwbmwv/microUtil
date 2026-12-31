# SPDX-FileCopyrightText: 2026 James Baldwin
# SPDX-License-Identifier: Apache-2.0

if(CONFIG_MICROUTIL)
  zephyr_include_directories(${CMAKE_CURRENT_LIST_DIR}/../include)
  if(CONFIG_MICROUTIL_ETL)
    if(NOT EXISTS "${CMAKE_CURRENT_LIST_DIR}/../external/etl/include/etl/expected.h")
      message(FATAL_ERROR "microUtil: ETL submodule missing at external/etl")
    endif()
    zephyr_include_directories(${CMAKE_CURRENT_LIST_DIR}/../external/etl/include)
  endif()
  if(CONFIG_MICROUTIL_MDSPAN)
    if(NOT EXISTS "${CMAKE_CURRENT_LIST_DIR}/../external/mdspan/include/mdspan/mdspan.hpp")
      message(FATAL_ERROR "microUtil: Kokkos MDSpan submodule missing at external/mdspan")
    endif()
    zephyr_include_directories(${CMAKE_CURRENT_LIST_DIR}/../external/mdspan/include)
  endif()
endif()
