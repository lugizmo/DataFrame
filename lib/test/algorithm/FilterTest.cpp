// Filename: FilterTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test the lazy Filter range adaptor.
//
// ✅ Filter - Filter(range, predicate) / range | Filter(predicate)
//

#include "gtest/gtest.h"

#include <array>
#include <ranges>

#include "lugizmo/dataframe/Algorithms.h"

using namespace lgz::view;

/**
 * @brief Filter supports direct and pipeline syntax while retaining lazy write-through access.
 * @see   lgz::view::Filter
 */
TEST(AlgoView, FilterRange)
{
    auto values = std::array{1, 2, 3, 4, 5};
    auto const even = [](int const value) { return value % 2 == 0; };

    auto direct = Filter(values, even);
    EXPECT_EQ(std::ranges::distance(direct), 2);

    auto piped = values | Filter(even);
    for (int& value : piped) value *= 10;

    EXPECT_EQ(values, (std::array{1, 20, 3, 40, 5}));
}
