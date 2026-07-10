// Filename: PredicatesTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test terminal predicate actions.
//
// ✅ AllOf    - AllOf(range, predicate) / range | AllOf(predicate)
// ✅ AnyOf    - AnyOf(range, predicate) / range | AnyOf(predicate)
// ✅ NoneOf   - NoneOf(range, predicate) / range | NoneOf(predicate)
// ✅ IsSorted - IsSorted(range) / range | IsSorted()
//

#include "gtest/gtest.h"

#include <array>
#include <span>

#include "lugizmo/dataframe/DataFrame.h"

using namespace lgz;

namespace {

    auto BuildSortedFrame() -> DataFrame<int, int, int>
    {
        auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1}, {0, 1});
        dataframe[0, 0] = 1;
        dataframe[1, 0] = 2;
        dataframe[0, 1] = 3;
        dataframe[1, 1] = 4;
        return dataframe;
    }

} // namespace

/**
 * @brief AllOf returns whether every projected range element satisfies the predicate.
 * @see   lgz::act::AllOf
 */
TEST(AlgoAct, AllOfRange)
{
    auto const values   = std::array{2, 4, 6};
    auto const positive = [](int const value) { return value > 0; };
    auto const odd      = [](int const value) { return value % 2 != 0; };

    EXPECT_TRUE(act::AllOf(std::span{values}, positive));
    EXPECT_FALSE(act::AllOf(std::span{values}, odd));
    EXPECT_TRUE(std::span{values} | act::AllOf(positive));
}

/**
 * @brief AllOf uses DataFrame Values() in physical storage order.
 * @see   lgz::act::AllOf
 */
TEST(AlgoAct, AllOfDataFrame)
{
    auto dataframe = BuildSortedFrame();

    EXPECT_TRUE(act::AllOf(dataframe.Values(), [](int const value) { return value > 0; }));
    EXPECT_TRUE(dataframe.Values() | act::AllOf([](int const value) { return value < 5; }));
    EXPECT_TRUE(act::AllOf(std::as_const(dataframe).Values(), [](int const value) { return value != 0; }));
}

/**
 * @brief AnyOf returns whether any projected range element satisfies the predicate.
 * @see   lgz::act::AnyOf
 */
TEST(AlgoAct, AnyOfRange)
{
    auto const values = std::array{2, 4, 6};
    auto const odd    = [](int const value) { return value % 2 != 0; };
    auto const large  = [](int const value) { return value > 5; };

    EXPECT_FALSE(act::AnyOf(std::span{values}, odd));
    EXPECT_TRUE(act::AnyOf(std::span{values}, large));
    EXPECT_TRUE(std::span{values} | act::AnyOf(large));
}

/**
 * @brief AnyOf uses DataFrame Values() in physical storage order.
 * @see   lgz::act::AnyOf
 */
TEST(AlgoAct, AnyOfDataFrame)
{
    auto dataframe = BuildSortedFrame();

    EXPECT_TRUE(act::AnyOf(dataframe.Values(), [](int const value) { return value == 3; }));
    EXPECT_TRUE(dataframe.Values() | act::AnyOf([](int const value) { return value == 4; }));
    EXPECT_FALSE(act::AnyOf(std::as_const(dataframe).Values(), [](int const value) { return value < 0; }));
}

/**
 * @brief NoneOf returns whether no projected range element satisfies the predicate.
 * @see   lgz::act::NoneOf
 */
TEST(AlgoAct, NoneOfRange)
{
    auto const values = std::array{2, 4, 6};
    auto const odd    = [](int const value) { return value % 2 != 0; };
    auto const large  = [](int const value) { return value > 5; };

    EXPECT_TRUE(act::NoneOf(std::span{values}, odd));
    EXPECT_FALSE(act::NoneOf(std::span{values}, large));
    EXPECT_TRUE(std::span{values} | act::NoneOf(odd));
}

/**
 * @brief NoneOf uses DataFrame Values() in physical storage order.
 * @see   lgz::act::NoneOf
 */
TEST(AlgoAct, NoneOfDataFrame)
{
    auto dataframe = BuildSortedFrame();

    EXPECT_TRUE(act::NoneOf(dataframe.Values(), [](int const value) { return value < 0; }));
    EXPECT_TRUE(dataframe.Values() | act::NoneOf([](int const value) { return value > 10; }));
    EXPECT_FALSE(act::NoneOf(std::as_const(dataframe).Values(), [](int const value) { return value == 2; }));
}

/**
 * @brief IsSorted returns whether the projected range is sorted.
 * @see   lgz::act::IsSorted
 */
TEST(AlgoAct, IsSortedRange)
{
    auto const sorted   = std::array{1, 2, 3};
    auto const unsorted = std::array{1, 3, 2};

    EXPECT_TRUE(act::IsSorted(std::span{sorted}));
    EXPECT_FALSE(act::IsSorted(std::span{unsorted}));
    EXPECT_TRUE(std::span{sorted} | act::IsSorted());
}

/**
 * @brief IsSorted uses DataFrame Values() in physical storage order.
 * @see   lgz::act::IsSorted
 */
TEST(AlgoAct, IsSortedDataFrame)
{
    auto dataframe = BuildSortedFrame();

    EXPECT_TRUE(act::IsSorted(dataframe.Values()));
    EXPECT_TRUE(dataframe.Values() | act::IsSorted());
    EXPECT_TRUE(act::IsSorted(std::as_const(dataframe).Values()));

    dataframe[0, 1] = 0;
    EXPECT_FALSE(act::IsSorted(dataframe.Values()));
}
