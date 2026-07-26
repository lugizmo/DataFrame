// Filename: TransformTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test the lazy Transform range adaptor.
//
// ✅ Transform - Transform(expression, function) / expression | Transform(function)
//

#include "gtest/gtest.h"

#include <ranges>
#include <utility>
#include <vector>

#include "lugizmo/dataframe/DataFrame.h"

using namespace lgz;

namespace {

    template<typename Range>
    concept CanTransform = requires(Range range) { view::Transform(range, [](int value) { return value; }); };

    static_assert(!CanTransform<std::vector<int>>);
    static_assert(!CanTransform<decltype(std::declval<DataFrame<int, int, int>&>().ViewField(0))>);
    static_assert(CanTransform<decltype(std::declval<DataFrame<int, int, int>&>() | view::Field(0))>);

} // namespace

/**
 * @brief Transform supports direct and pipeline syntax while retaining expression identity.
 * @see   lgz::view::Transform
 */
TEST(AlgoView, TransformExpression)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1, 2}, {0}, {{1, 2, 3}});

    auto direct = view::Transform(dataframe | view::Record(0), [](int const value) { return value * 2; });
    static_assert(act::internal::DFExpressionRange<decltype(direct)>);
    EXPECT_EQ((direct | act::Min()), 2);

    auto piped = dataframe | view::Record(0) | view::Transform([](int const value) { return value * 3; });
    EXPECT_EQ((piped | act::Max()), 9);
}

/**
 * @brief Transform is lazy and does not mutate the source expression when created.
 * @see   lgz::view::Transform
 */
TEST(AlgoView, TransformLazy)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1, 2}, {0}, {{1, 2, 3}});
    auto calls     = 0;

    auto transformed = dataframe | view::Record(0) |
                       view::Transform([&calls](int const value) {
                           ++calls;
                           return value + 10;
                       });

    EXPECT_EQ(calls, 0);
    EXPECT_EQ((dataframe[0, 0]), 1);

    auto sum = 0;
    for(auto const value : transformed) sum += value;

    EXPECT_EQ(sum, 36);
    EXPECT_EQ(calls, 3);
    EXPECT_EQ((dataframe[0, 0]), 1);
}

/**
 * @brief Transform applies an optional projection before invoking the transform function.
 * @see   lgz::view::Transform
 */
TEST(AlgoView, TransformProjection)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1, 2}, {0}, {{1, 2, 3}});

    auto values = view::Transform(dataframe | view::RecordIndexed(0),
                                  [](int const value) { return value * 4; },
                                  [](auto const entry) { return entry.val; });

    EXPECT_EQ((values | act::Min()), 4);
    EXPECT_EQ((values | act::Max()), 12);
}
