// Filename: PredicatesTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test terminal predicate actions.
//
// ✅ AllOf    - AllOf(expression, predicate) / expression | AllOf(predicate)
// ✅ AnyOf    - AnyOf(expression, predicate) / expression | AnyOf(predicate)
// ✅ NoneOf   - NoneOf(expression, predicate) / expression | NoneOf(predicate)
// ✅ IsSorted - IsSorted(expression) / expression | IsSorted()
//

#include "gtest/gtest.h"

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
 * @brief AllOf returns whether every projected expression element satisfies the predicate.
 * @see   lgz::act::AllOf
 */
TEST(AlgoAct, AllOfExpression)
{
    auto dataframe      = BuildSortedFrame();
    auto const positive = [](int const value) { return value > 0; };
    auto const odd      = [](int const value) { return value % 2 != 0; };

    EXPECT_TRUE(act::AllOf(dataframe | view::Record(0), positive));
    EXPECT_FALSE(act::AllOf(dataframe | view::Record(0), odd));
    EXPECT_TRUE(dataframe | view::Record(0) | act::AllOf(positive));
}

/**
 * @brief AllOf supports const DataFrame expressions.
 * @see   lgz::act::AllOf
 */
TEST(AlgoAct, AllOfDataFrame)
{
    auto dataframe = BuildSortedFrame();

    EXPECT_TRUE(act::AllOf(dataframe | view::Field(0), [](int const value) { return value > 0; }));
    EXPECT_TRUE(dataframe | view::Field(1) | act::AllOf([](int const value) { return value < 5; }));
    EXPECT_TRUE(act::AllOf(std::as_const(dataframe) | view::Field(0), [](int const value) { return value != 0; }));
}

/**
 * @brief AnyOf returns whether any projected expression element satisfies the predicate.
 * @see   lgz::act::AnyOf
 */
TEST(AlgoAct, AnyOfExpression)
{
    auto dataframe    = BuildSortedFrame();
    auto const odd    = [](int const value) { return value % 2 != 0; };
    auto const large  = [](int const value) { return value > 5; };

    EXPECT_TRUE(act::AnyOf(dataframe | view::Record(0), odd));
    EXPECT_FALSE(act::AnyOf(dataframe | view::Record(0), large));
    EXPECT_TRUE(dataframe | view::Field(0) | act::AnyOf(odd));
}

/**
 * @brief AnyOf supports const DataFrame expressions.
 * @see   lgz::act::AnyOf
 */
TEST(AlgoAct, AnyOfDataFrame)
{
    auto dataframe = BuildSortedFrame();

    EXPECT_TRUE(act::AnyOf(dataframe | view::Field(0), [](int const value) { return value == 3; }));
    EXPECT_TRUE(dataframe | view::Field(1) | act::AnyOf([](int const value) { return value == 4; }));
    EXPECT_FALSE(act::AnyOf(std::as_const(dataframe) | view::Field(0), [](int const value) { return value < 0; }));
}

/**
 * @brief NoneOf returns whether no projected expression element satisfies the predicate.
 * @see   lgz::act::NoneOf
 */
TEST(AlgoAct, NoneOfExpression)
{
    auto dataframe    = BuildSortedFrame();
    auto const odd    = [](int const value) { return value % 2 != 0; };
    auto const large  = [](int const value) { return value > 5; };

    EXPECT_FALSE(act::NoneOf(dataframe | view::Record(0), odd));
    EXPECT_TRUE(act::NoneOf(dataframe | view::Record(0), large));
    EXPECT_TRUE(dataframe | view::Record(0) | act::NoneOf(large));
}

/**
 * @brief NoneOf supports const DataFrame expressions.
 * @see   lgz::act::NoneOf
 */
TEST(AlgoAct, NoneOfDataFrame)
{
    auto dataframe = BuildSortedFrame();

    EXPECT_TRUE(act::NoneOf(dataframe | view::Field(0), [](int const value) { return value < 0; }));
    EXPECT_TRUE(dataframe | view::Field(1) | act::NoneOf([](int const value) { return value > 10; }));
    EXPECT_FALSE(act::NoneOf(std::as_const(dataframe) | view::Field(1), [](int const value) { return value == 2; }));
}

/**
 * @brief IsSorted returns whether the projected expression is sorted.
 * @see   lgz::act::IsSorted
 */
TEST(AlgoAct, IsSortedExpression)
{
    auto dataframe = BuildSortedFrame();

    EXPECT_TRUE(act::IsSorted(dataframe | view::Record(0)));
    EXPECT_TRUE(dataframe | view::Record(1) | act::IsSorted());
}

/**
 * @brief IsSorted supports const DataFrame expressions.
 * @see   lgz::act::IsSorted
 */
TEST(AlgoAct, IsSortedDataFrame)
{
    auto dataframe = BuildSortedFrame();

    EXPECT_TRUE(act::IsSorted(dataframe | view::Field(0)));
    EXPECT_TRUE(dataframe | view::Field(1) | act::IsSorted());
    EXPECT_TRUE(act::IsSorted(std::as_const(dataframe) | view::Field(0)));

    dataframe[0, 1] = 0;
    EXPECT_FALSE(act::IsSorted(dataframe | view::Field(0)));
}
