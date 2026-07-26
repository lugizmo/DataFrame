// Filename: ExtremaTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test terminal extrema actions.
//
// ✅ Min    - Min(expression) / expression | Min()
// ✅ Max    - Max(expression) / expression | Max()
// ✅ MinMax - MinMax(expression) / expression | MinMax()
//

#include "gtest/gtest.h"

#include <array>
#include <optional>
#include <utility>
#include <vector>

#include "lugizmo/dataframe/DataFrame.h"

using namespace lgz;

namespace {

    auto BuildFrame() -> DataFrame<int, int, int>
    {
        auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1}, {0, 1});
        dataframe[0, 0] = 4;
        dataframe[1, 0] = 1;
        dataframe[0, 1] = 9;
        dataframe[1, 1] = 2;
        return dataframe;
    }

} // namespace

namespace {

    template<typename Range>
    concept CanMin = requires(Range range) { act::Min(range); };

    template<typename Range>
    concept CanPipeMin = requires(Range range) { std::move(range) | act::Min(); };

    static_assert(!CanMin<std::vector<int>>);
    static_assert(!CanPipeMin<std::vector<int>>);
    static_assert(!CanMin<decltype(std::declval<DataFrame<int, int, int>&>().ViewField(0))>);
    static_assert(CanMin<decltype(std::declval<DataFrame<int, int, int>&>() | view::Field(0))>);

} // namespace

/**
 * @brief Min returns the smallest copied expression value or an empty optional for an empty expression.
 * @see   lgz::act::Min
 */
TEST(AlgoAct, MinExpression)
{
    auto dataframe = BuildFrame();

    EXPECT_EQ(act::Min(dataframe | view::Record(0)), std::optional{1});
    EXPECT_EQ((dataframe | view::Record(0) | act::Min()), std::optional{1});
    EXPECT_EQ(act::Min(std::as_const(dataframe) | view::Record(0)), std::optional{1});

    auto empty = DataFrame<int, int, int>{};
    EXPECT_FALSE((empty | view::Record(0) | act::Min()).has_value());
}

/**
 * @brief Max returns the largest copied expression value or an empty optional for an empty expression.
 * @see   lgz::act::Max
 */
TEST(AlgoAct, MaxExpression)
{
    auto dataframe = BuildFrame();

    EXPECT_EQ(act::Max(dataframe | view::Record(1)), std::optional{9});
    EXPECT_EQ((dataframe | view::Record(1) | act::Max()), std::optional{9});
    EXPECT_EQ(act::Max(std::as_const(dataframe) | view::Record(1)), std::optional{9});
}

/**
 * @brief MinMax returns the smallest and largest copied expression values or an empty optional for an empty expression.
 * @see   lgz::act::MinMax
 */
TEST(AlgoAct, MinMaxExpression)
{
    auto dataframe = BuildFrame();

    auto const direct = act::MinMax(dataframe | view::Record(0));
    ASSERT_TRUE(direct.has_value());
    EXPECT_EQ(direct->min, 1);
    EXPECT_EQ(direct->max, 4);

    auto const piped = dataframe | view::Record(0) | act::MinMax();
    ASSERT_TRUE(piped.has_value());
    EXPECT_EQ(piped->min, 1);
    EXPECT_EQ(piped->max, 4);

    auto const constFrame = act::MinMax(std::as_const(dataframe) | view::Record(1));
    ASSERT_TRUE(constFrame.has_value());
    EXPECT_EQ(constFrame->min, 2);
    EXPECT_EQ(constFrame->max, 9);
}
