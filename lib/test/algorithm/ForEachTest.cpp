// Filename: ForEachTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test the free ForEach algorithm overloads.
//
// ✅ Expression - ForEach(expression, function)
//

#include "gtest/gtest.h"

#include <algorithm>
#include <array>
#include <ranges>
#include <span>
#include <type_traits>

#include "lugizmo/dataframe/DataFrame.h"

using namespace lgz;
using namespace lgz::act;

namespace {

    using DF = DataFrame<int, int, int>;

    constexpr int FIELD_COUNT  = 5;
    constexpr int RECORD_COUNT = 10;

    auto BuildFrame(std::span<int const> const record) -> DF
    {
        auto dataframe = DF();
        for (int field = 0; field < FIELD_COUNT; ++field) dataframe.AddField(field);
        for (int row = 0; row < RECORD_COUNT; ++row) dataframe.AddRecordPopulated(row, record);
        return dataframe;
    }

} // namespace

/**
 * @brief ForEach traverses mutable and const DataFrame expressions.
 * @see   lgz::act::ForEach
 */
TEST(AlgoAct, ForEachExpression)
{
    constexpr auto record = std::array{1, 2, 3, 4, 5};
    auto dataframe        = BuildFrame(record);

    auto expression = dataframe | view::Record(0);
    auto result = ForEach(expression, [](int& value) { ++value; });
    EXPECT_EQ(result.in, expression.end());
    ASSERT_NE(dataframe.GetValue(0, 0), nullptr);
    ASSERT_NE(dataframe.GetValue(4, 0), nullptr);
    EXPECT_EQ(*dataframe.GetValue(0, 0), 2);
    EXPECT_EQ(*dataframe.GetValue(4, 0), 6);

    auto visited = std::size_t{0};
    auto constExpression = std::as_const(dataframe) | view::Record(0);
    static_assert(std::is_same_v<std::ranges::range_reference_t<decltype(constExpression)>, int const&>);
    ForEach(constExpression, [&visited](int const& value) {
        EXPECT_GT(value, 0);
        ++visited;
    });
    EXPECT_EQ(visited, static_cast<std::size_t>(FIELD_COUNT));
}

/**
 * @brief ForEach applies uniformly to DataFrame expressions created from selectors.
 * @see   lgz::act::ForEach
 */
TEST(AlgoAct, ForEachSelectedExpressions)
{
    constexpr auto record = std::array{1, 2, 3, 4, 5};
    auto dataframe        = BuildFrame(record);

    auto field = dataframe | view::Field(1);
    ForEach(field, [](int& value) { value += 2; });
    EXPECT_TRUE(std::ranges::all_of(field, [](int const value) { return value == 4; }));

    auto selected = dataframe | view::Record(0);
    ForEach(selected, [](int& value) { value *= 2; });
    EXPECT_EQ((dataframe[0, 0]), 2);
    EXPECT_EQ((dataframe[1, 0]), 8);
}
