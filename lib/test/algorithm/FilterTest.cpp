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

#include <optional>
#include <ranges>

#include "lugizmo/dataframe/DataFrame.h"

using namespace lgz;

/**
 * @brief Filter supports direct and pipeline syntax while retaining lazy write-through access.
 * @see   lgz::view::Filter
 */
TEST(AlgoView, FilterRange)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1, 2, 3, 4}, {0}, {{1, 2, 3, 4, 5}});
    auto const even = [](int const value) { return value % 2 == 0; };

    auto direct = view::Filter(dataframe | view::Record(0), even);
    static_assert(act::internal::DFExpressionRange<decltype(direct)>);
    EXPECT_EQ(std::ranges::distance(direct), 2);

    auto piped = dataframe | view::Record(0) | view::Filter(even);
    for (int& value : piped) value *= 10;

    EXPECT_EQ((dataframe[1, 0]), 20);
    EXPECT_EQ((dataframe[3, 0]), 40);

    auto const selected = (dataframe | view::Record(0)) |
                          view::Filter([](int const value) { return value > 10; }) |
                          view::Filter([](int const value) { return value < 30; }) |
                          act::Min();
    EXPECT_EQ(selected, std::optional{20});
}
