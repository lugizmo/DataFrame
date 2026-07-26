// Filename: AlgorithmTraits.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_TRAITS_H
#define LUGIZMO_DATAFRAME_ALGORITHM_TRAITS_H

#include <concepts>
#include <functional>
#include <ranges>
#include <type_traits>

namespace lgz {

    template<typename T, typename F, typename R, typename L>
    struct DataFrame;

    template<typename View>
    class DFExpression;

} // namespace lgz

namespace lgz::act::internal {

    template<typename>
    struct IsDataFrame : std::false_type {};

    template<typename T, typename F, typename R, typename L>
    struct IsDataFrame<DataFrame<T, F, R, L>> : std::true_type {};

    template<typename Type>
    inline constexpr bool IsDataFrameV = IsDataFrame<std::remove_cvref_t<Type>>::value;

    template<typename Type>
    concept NotDataFrame = !IsDataFrameV<Type>;

    template<typename>
    struct IsDFExpression : std::false_type {};

    template<typename View>
    struct IsDFExpression<DFExpression<View>> : std::true_type {};

    template<typename Type>
    concept DFExpressionRange = IsDFExpression<std::remove_cvref_t<Type>>::value && std::ranges::input_range<Type>;

    template<typename Range, typename Value>
    concept FillCompatible =
            DFExpressionRange<Range> &&
            std::ranges::viewable_range<Range> &&
            std::ranges::output_range<std::views::all_t<Range>, Value const&>;

    template<typename Range, typename Function, typename Projection>
    concept ForEachCompatible =
            DFExpressionRange<Range> &&
            std::indirectly_unary_invocable<Function, std::projected<std::ranges::iterator_t<Range>, Projection>>;

    template<typename Range, typename Predicate, typename Projection>
    concept PredicateCompatible =
            DFExpressionRange<Range> &&
            std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<Range>, Projection>>;

    template<typename Range, typename Compare, typename Projection>
    concept SortedCompatible =
            DFExpressionRange<Range> &&
            std::ranges::forward_range<Range> &&
            std::indirect_strict_weak_order<Compare,
                                            std::projected<std::ranges::iterator_t<Range>, Projection>,
                                            std::projected<std::ranges::iterator_t<Range>, Projection>>;

    template<typename Range, typename Compare, typename Projection>
    concept ExtremaCompatible =
            SortedCompatible<Range, Compare, Projection> &&
            std::copy_constructible<std::ranges::range_value_t<Range>> &&
            std::constructible_from<std::ranges::range_value_t<Range>, std::ranges::range_reference_t<Range>>;

} // namespace lgz::act::internal

#endif // LUGIZMO_DATAFRAME_ALGORITHM_TRAITS_H
