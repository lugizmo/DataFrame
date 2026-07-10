// Filename: ExtremaTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test terminal extrema actions.
//
// ✅ Min    - Min(range) / range | Min()
// ✅ Max    - Max(range) / range | Max()
// ✅ MinMax - MinMax(range) / range | MinMax()
//

#include "gtest/gtest.h"

#include <array>
#include <optional>
#include <span>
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

} // namespace

/**
 * @brief Min returns the smallest copied range value or an empty optional for an empty range.
 * @see   lgz::act::Min
 */
TEST(AlgoAct, MinRange)
{
    auto const values = std::array{4, 1, 9, 2};
    EXPECT_EQ(act::Min(std::span{values}), std::optional{1});
    EXPECT_EQ(std::span{values} | act::Min(), std::optional{1});

    auto const empty = std::span<int const>{};
    EXPECT_FALSE(act::Min(empty).has_value());

}

/**
 * @brief Min uses DataFrame Values() in physical storage order.
 * @see   lgz::act::Min
 */
TEST(AlgoAct, MinDataFrame)
{
    auto dataframe = BuildFrame();

    EXPECT_EQ(act::Min(dataframe.Values()), std::optional{1});
    EXPECT_EQ(dataframe.Values() | act::Min(), std::optional{1});
    EXPECT_EQ(act::Min(std::as_const(dataframe).Values()), std::optional{1});
}

/**
 * @brief Max returns the largest copied range value or an empty optional for an empty range.
 * @see   lgz::act::Max
 */
TEST(AlgoAct, MaxRange)
{
    auto const values = std::array{4, 1, 9, 2};
    EXPECT_EQ(act::Max(std::span{values}), std::optional{9});
    EXPECT_EQ(std::span{values} | act::Max(), std::optional{9});

    auto const empty = std::span<int const>{};
    EXPECT_FALSE(act::Max(empty).has_value());
}

/**
 * @brief Max uses DataFrame Values() in physical storage order.
 * @see   lgz::act::Max
 */
TEST(AlgoAct, MaxDataFrame)
{
    auto dataframe = BuildFrame();

    EXPECT_EQ(act::Max(dataframe.Values()), std::optional{9});
    EXPECT_EQ(dataframe.Values() | act::Max(), std::optional{9});
    EXPECT_EQ(act::Max(std::as_const(dataframe).Values()), std::optional{9});
}

/**
 * @brief MinMax returns the smallest and largest copied range values or an empty optional for an empty range.
 * @see   lgz::act::MinMax
 */
TEST(AlgoAct, MinMaxRange)
{
    auto const values = std::array{4, 1, 9, 2};

    auto const direct = act::MinMax(std::span{values});
    ASSERT_TRUE(direct.has_value());
    EXPECT_EQ(direct->min, 1);
    EXPECT_EQ(direct->max, 9);

    auto const piped = std::span{values} | act::MinMax();
    ASSERT_TRUE(piped.has_value());
    EXPECT_EQ(piped->min, 1);
    EXPECT_EQ(piped->max, 9);

    auto const empty = std::span<int const>{};
    EXPECT_FALSE(act::MinMax(empty).has_value());
}

/**
 * @brief MinMax uses DataFrame Values() in physical storage order.
 * @see   lgz::act::MinMax
 */
TEST(AlgoAct, MinMaxDataFrame)
{
    auto dataframe = BuildFrame();

    auto const direct = act::MinMax(dataframe.Values());
    ASSERT_TRUE(direct.has_value());
    EXPECT_EQ(direct->min, 1);
    EXPECT_EQ(direct->max, 9);

    auto const piped = dataframe.Values() | act::MinMax();
    ASSERT_TRUE(piped.has_value());
    EXPECT_EQ(piped->min, 1);
    EXPECT_EQ(piped->max, 9);

    auto const constFrame = act::MinMax(std::as_const(dataframe).Values());
    ASSERT_TRUE(constFrame.has_value());
    EXPECT_EQ(constFrame->min, 1);
    EXPECT_EQ(constFrame->max, 9);
}
