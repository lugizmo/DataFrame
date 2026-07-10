// Filename: FillTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test the eager, chain-preserving Fill algorithm.
//
// ✅ Range     - Fill(range, value) / range | Fill(value)
// ✅ DataFrame - Fill(dataframe, value) / dataframe | Fill(value)
//

#include "gtest/gtest.h"

#include <algorithm>
#include <array>
#include <ranges>
#include <span>

#include "lugizmo/dataframe/DataFrame.h"

using namespace lgz;

/**
 * @brief Fill mutates a range and safely returns it for further composition.
 * @see   lgz::act::Fill
 */
TEST(AlgoAct, FillRange)
{
    auto values = std::array{1, 2, 3, 4};

    auto filled = act::Fill(std::span{values}, 7);
    EXPECT_TRUE(std::ranges::all_of(filled, [](int const value) { return value == 7; }));

    auto piped = std::span{values} | act::Fill(4) | view::Filter([](int const value) { return value == 4; });
    EXPECT_EQ(std::ranges::distance(piped), static_cast<std::ptrdiff_t>(values.size()));
}

/**
 * @brief Fill mutates DataFrame Values() and supports direct and pipeline syntax.
 * @see   lgz::act::Fill
 */
TEST(AlgoAct, FillDataFrame)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1}, {0, 1});

    auto field = act::Fill(dataframe.ViewField(0), 5);
    EXPECT_TRUE(std::ranges::all_of(field, [](int const value) { return value == 5; }));

    auto direct = act::Fill(dataframe.Values(), 3);
    EXPECT_TRUE(std::ranges::all_of(direct, [](int const value) { return value == 3; }));

    auto piped = dataframe.Values() | act::Fill(9) | view::Filter([](int const value) { return value > 5; });
    EXPECT_EQ(std::ranges::distance(piped), static_cast<std::ptrdiff_t>(dataframe.Size()));
    EXPECT_TRUE(std::ranges::all_of(dataframe.Values(), [](int const value) { return value == 9; }));
}

/**
 * @brief view::Fill lazily yields a constant without mutating its source range.
 * @see   lgz::view::Fill
 */
TEST(AlgoView, FillRange)
{
    auto values = std::array{1, 2, 3, 4};

    auto direct = view::Fill(values, 8);
    EXPECT_EQ(values, (std::array{1, 2, 3, 4}));
    EXPECT_TRUE(std::ranges::all_of(direct, [](int const value) { return value == 8; }));
    EXPECT_EQ(values, (std::array{1, 2, 3, 4}));

    auto piped = values | view::Fill(6);
    EXPECT_TRUE(std::ranges::all_of(piped, [](int const value) { return value == 6; }));
    EXPECT_EQ(values, (std::array{1, 2, 3, 4}));
}
