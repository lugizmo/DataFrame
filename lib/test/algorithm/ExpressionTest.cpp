// Filename: ExpressionTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test dataframe expression capability metadata.
//
// ✅ IsMutable    - expression mutability
// ✅ IsForward    - forward traversal support
// ✅ IsSized      - sized traversal support
// ✅ CanAssign    - assignment compatibility
// ✅ CanPredicate - predicate compatibility
// ✅ CanOrder     - ordering compatibility
//

#include "gtest/gtest.h"

#include <array>
#include <concepts>
#include <functional>
#include <memory>
#include <memory_resource>
#include <type_traits>
#include <utility>

#include "lugizmo/dataframe/DataFrame.h"

using namespace lgz;

namespace {

    struct PositivePredicate
    {
        [[nodiscard]] auto operator()(int value) const -> bool { return value > 0; }
    };

    struct BadPredicate
    {
        [[nodiscard]] auto operator()(int*) const -> bool { return false; }
    };

    struct BadCompare
    {
        [[nodiscard]] auto operator()(int*, int*) const -> bool { return false; }
    };

    using MutableExpression = decltype(std::declval<DataFrame<int, int, int>&>() | view::Field(0));
    using ConstExpression   = decltype(std::declval<DataFrame<int, int, int> const&>() | view::Field(0));
    using FilterExpression  = decltype(std::declval<MutableExpression>() | view::Filter(PositivePredicate{}));

    static_assert(std::same_as<MutableExpression::ExpressionTag, internal::DFExpressionTag>);
    static_assert(internal::DFExpressionRange<MutableExpression>);
    static_assert(internal::DFExpressionRange<ConstExpression>);
    static_assert(internal::DFExpressionRange<FilterExpression>);
    static_assert(!internal::DFExpressionRange<std::ranges::ref_view<std::array<int, 1>>>);

    static_assert(MutableExpression::IsMutable);
    static_assert(MutableExpression::IsForward);
    static_assert(MutableExpression::IsSized);
    static_assert(MutableExpression::CanAssign<int>);
    static_assert(MutableExpression::CanPredicate<PositivePredicate>);
    static_assert(!MutableExpression::CanPredicate<BadPredicate>);
    static_assert(MutableExpression::CanOrder<std::ranges::less>);
    static_assert(!MutableExpression::CanOrder<BadCompare>);

    static_assert(!ConstExpression::IsMutable);
    static_assert(ConstExpression::IsForward);
    static_assert(ConstExpression::IsSized);
    static_assert(!ConstExpression::CanAssign<int>);
    static_assert(ConstExpression::CanPredicate<PositivePredicate>);
    static_assert(ConstExpression::CanOrder<std::ranges::less>);

    static_assert(FilterExpression::IsMutable);
    static_assert(FilterExpression::IsForward);
    static_assert(!FilterExpression::IsSized);

} // namespace

/**
 * @brief DFExpression exposes compile-time capability metadata for algorithms.
 * @see   lgz::DFExpression
 */
TEST(AlgoExpression, Capabilities)
{
    auto dataframe  = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1}, {0, 1});
    auto expression = dataframe | view::Field(0);

    EXPECT_TRUE(decltype(expression)::IsMutable);
    EXPECT_TRUE(decltype(expression)::IsForward);
    EXPECT_TRUE(decltype(expression)::IsSized);
}

/**
 * @brief DFExpression carries the source dataframe memory resource through lazy adaptors.
 * @see   lgz::DFExpressionMeta
 */
TEST(AlgoExpression, MemoryResource)
{
    auto resource  = std::make_shared<std::pmr::monotonic_buffer_resource>();
    auto dataframe = DataFrame<int, int, int>{0, resource};
    dataframe.AddFields(std::array{0, 1});
    dataframe.AddRecords(std::array{0, 1});

    auto expression = dataframe | view::Field(0);
    EXPECT_EQ(expression.Meta().memoryResource, resource.get());
    EXPECT_EQ(expression.MemoryResource(), resource.get());

    auto filtered = expression | view::Filter([](int const value) { return value == 0; });
    EXPECT_EQ(filtered.Meta().memoryResource, resource.get());
    EXPECT_EQ(filtered.MemoryResource(), resource.get());

    auto transformed = expression | view::Transform([](int const value) { return value + 1; });
    EXPECT_EQ(transformed.Meta().memoryResource, resource.get());
    EXPECT_EQ(transformed.MemoryResource(), resource.get());

    auto filled = expression | view::Fill(4);
    EXPECT_EQ(filled.Meta().memoryResource, resource.get());
    EXPECT_EQ(filled.MemoryResource(), resource.get());
}
