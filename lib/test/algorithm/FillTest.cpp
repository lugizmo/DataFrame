// Filename: FillTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test the eager, chain-preserving Fill algorithm.
//
// ✅ Expression - Fill(expression, value) / expression | Fill(value)
//

#include "gtest/gtest.h"

#include <algorithm>
#include <array>
#include <ranges>

#include "lugizmo/dataframe/DataFrame.h"

using namespace lgz;

/**
 * @brief Fill mutates an expression and safely returns it for further composition.
 * @see   lgz::act::Fill
 */
TEST(AlgoAct, FillExpression)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1}, {0, 1});

    auto filled = act::Fill(dataframe | view::Record(0), 7);
    EXPECT_TRUE(std::ranges::all_of(filled, [](int const value) { return value == 7; }));

    auto piped = dataframe | view::Record(1) | act::Fill(4) | view::Filter([](int const value) { return value == 4; });
    EXPECT_EQ(std::ranges::distance(piped), static_cast<std::ptrdiff_t>(dataframe.FieldSize()));
}

/**
 * @brief Fill mutates selected DataFrame expressions and supports direct and pipeline syntax.
 * @see   lgz::act::Fill
 */
TEST(AlgoAct, FillDataFrame)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1}, {0, 1});

    auto field = act::Fill(dataframe | view::Field(0), 5);
    EXPECT_TRUE(std::ranges::all_of(field, [](int const value) { return value == 5; }));

    auto direct = act::Fill(dataframe | view::Field(1), 3);
    EXPECT_TRUE(std::ranges::all_of(direct, [](int const value) { return value == 3; }));

    auto piped = dataframe | view::Record(0) | act::Fill(9) | view::Filter([](int const value) { return value > 5; });
    EXPECT_EQ(std::ranges::distance(piped), static_cast<std::ptrdiff_t>(dataframe.FieldSize()));
    EXPECT_TRUE(std::ranges::all_of(dataframe.ViewRecord(0), [](int const value) { return value == 9; }));
}

/**
 * @brief view::Fill lazily yields a constant without mutating its source range.
 * @see   lgz::view::Fill
 */
TEST(AlgoView, FillExpression)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1}, {0, 1});

    auto direct = view::Fill(dataframe | view::Record(0), 8);
    EXPECT_TRUE(std::ranges::all_of(direct, [](int const value) { return value == 8; }));
    EXPECT_TRUE(std::ranges::all_of(dataframe.ViewRecord(0), [](int const value) { return value == 0; }));

    auto piped = dataframe | view::Record(1) | view::Fill(6);
    EXPECT_TRUE(std::ranges::all_of(piped, [](int const value) { return value == 6; }));
    EXPECT_TRUE(std::ranges::all_of(dataframe.ViewRecord(1), [](int const value) { return value == 0; }));
}
