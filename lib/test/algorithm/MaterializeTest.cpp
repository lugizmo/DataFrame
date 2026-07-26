// Filename: MaterializeTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test the eager Materialize algorithm.
//
// ✅ Materialize - Materialize(expression) / expression | Materialize()
// ✅ Materialize - Materialize(expression, resource) / expression | Materialize(resource)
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
    concept CanMaterialize = requires(Range range) { act::Materialize(range); };

    static_assert(!CanMaterialize<std::vector<int>>);
    static_assert(!CanMaterialize<decltype(std::declval<DataFrame<int, int, int>&>().ViewField(0))>);
    static_assert(CanMaterialize<decltype(std::declval<DataFrame<int, int, int>&>() | view::Field(0))>);

} // namespace

/**
 * @brief Materialize copies an expression into a PMR vector using direct and pipeline syntax.
 * @see   lgz::act::Materialize
 */
TEST(AlgoAct, MaterializeExpression)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1, 2}, {0}, {{1, 2, 3}});

    auto direct = act::Materialize(dataframe | view::Record(0));
    EXPECT_EQ(direct, std::pmr::vector<int>({1, 2, 3}, direct.get_allocator()));

    auto piped = dataframe | view::Record(0) |
                 view::Transform([](int const value) { return value * 2; }) |
                 act::Materialize();
    EXPECT_EQ(piped, std::pmr::vector<int>({2, 4, 6}, piped.get_allocator()));
}

/**
 * @brief Materialize uses the expression memory resource by default and supports explicit overrides.
 * @see   lgz::act::Materialize
 */
TEST(AlgoAct, MaterializeMemoryResource)
{
    auto sourceResource = std::pmr::monotonic_buffer_resource{};
    auto overrideResource = std::pmr::monotonic_buffer_resource{};

    auto dataframe = DataFrame<int, int, int>{0, DataFrame<int, int, int>::MemRsc(&sourceResource, [](std::pmr::memory_resource*) {})};
    dataframe.AddFields(std::array{0, 1, 2});
    dataframe.AddRecord(0);

    auto expression = dataframe | view::Record(0);

    auto defaultResource = act::Materialize(expression);
    EXPECT_EQ(defaultResource.get_allocator().resource(), &sourceResource);

    auto explicitPointer = act::Materialize(expression, &overrideResource);
    EXPECT_EQ(explicitPointer.get_allocator().resource(), &overrideResource);

    auto explicitReference = act::Materialize(expression, overrideResource);
    EXPECT_EQ(explicitReference.get_allocator().resource(), &overrideResource);

    auto piped = expression | act::Materialize(overrideResource);
    EXPECT_EQ(piped.get_allocator().resource(), &overrideResource);
}
