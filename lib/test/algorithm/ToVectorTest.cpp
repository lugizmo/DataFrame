// Filename: ToVectorTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test the eager ToVector algorithm.
//
// ✅ ToVector - ToVector(expression) / expression | ToVector()
// ✅ ToVector - ToVector(expression, resource) / expression | ToVector(resource)
//

#include "gtest/gtest.h"

#include <array>
#include <memory_resource>
#include <ranges>
#include <utility>
#include <vector>

#include "lugizmo/dataframe/DataFrame.h"

using namespace lgz;

namespace {

    template<typename Range>
    concept CanToVector = requires(Range range) { act::ToVector(range); };

    static_assert(!CanToVector<std::vector<int>>);
    static_assert(!CanToVector<decltype(std::declval<DataFrame<int, int, int>&>().ViewField(0))>);
    static_assert(CanToVector<decltype(std::declval<DataFrame<int, int, int>&>() | view::Field(0))>);

} // namespace

/**
 * @brief ToVector copies an expression into a PMR vector using direct and pipeline syntax.
 * @see   lgz::act::ToVector
 */
TEST(AlgoAct, ToVectorExpression)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1, 2}, {0}, {{1, 2, 3}});

    auto direct = act::ToVector(dataframe | view::Record(0));
    EXPECT_EQ(direct, std::pmr::vector<int>({1, 2, 3}, direct.get_allocator()));

    auto piped = dataframe | view::Record(0) |
                 view::Transform([](int const value) { return value * 2; }) |
                 act::ToVector();
    EXPECT_EQ(piped, std::pmr::vector<int>({2, 4, 6}, piped.get_allocator()));
}

/**
 * @brief ToVector uses the expression memory resource by default and supports explicit overrides.
 * @see   lgz::act::ToVector
 */
TEST(AlgoAct, ToVectorMemoryResource)
{
    auto sourceResource = std::pmr::monotonic_buffer_resource{};
    auto overrideResource = std::pmr::monotonic_buffer_resource{};

    auto dataframe = DataFrame<int, int, int>{0, DataFrame<int, int, int>::MemRsc(&sourceResource, [](std::pmr::memory_resource*) {})};
    dataframe.AddFields(std::array{0, 1, 2});
    dataframe.AddRecord(0);

    auto expression = dataframe | view::Record(0);

    auto defaultResource = act::ToVector(expression);
    EXPECT_EQ(defaultResource.get_allocator().resource(), &sourceResource);

    auto explicitPointer = act::ToVector(expression, &overrideResource);
    EXPECT_EQ(explicitPointer.get_allocator().resource(), &overrideResource);

    auto explicitReference = act::ToVector(expression, overrideResource);
    EXPECT_EQ(explicitReference.get_allocator().resource(), &overrideResource);

    auto piped = expression | act::ToVector(overrideResource);
    EXPECT_EQ(piped.get_allocator().resource(), &overrideResource);
}
