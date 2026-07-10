// Filename: AlgorithmTraits.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_TRAITS_H
#define LUGIZMO_DATAFRAME_ALGORITHM_TRAITS_H

#include <concepts>
#include <cstddef>
#include <functional>
#include <ranges>
#include <span>
#include <type_traits>

namespace lgz {

    template<typename T, typename F, typename R, typename L>
    struct DataFrame;

    template<typename T, typename I>
    class DFView;

    template<typename T, typename I>
    class DFSpan;

    template<typename T, typename I, typename V>
    class DFViewIndexed;

    template<typename T, typename F, typename R, typename Layout, bool C>
    class DFSlice;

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
    struct IsDFView : std::false_type {};

    template<typename T, typename I>
    struct IsDFView<DFView<T, I>> : std::true_type {};

    template<typename>
    struct IsDFSpan : std::false_type {};

    template<typename T, typename I>
    struct IsDFSpan<DFSpan<T, I>> : std::true_type {};

    template<typename>
    struct IsDFViewIndexed : std::false_type {};

    template<typename T, typename I, typename V>
    struct IsDFViewIndexed<DFViewIndexed<T, I, V>> : std::true_type {};

    template<typename>
    struct IsDFSlice : std::false_type {};

    template<typename T, typename F, typename R, typename Layout, bool C>
    struct IsDFSlice<DFSlice<T, F, R, Layout, C>> : std::true_type {};

    template<typename>
    struct IsStdSpan : std::false_type {};

    template<typename T, std::size_t Extent>
    struct IsStdSpan<std::span<T, Extent>> : std::true_type {};

    template<typename Type>
    inline constexpr bool IsDFValueRangeV =
            IsDFView<std::remove_cvref_t<Type>>::value ||
            IsDFSpan<std::remove_cvref_t<Type>>::value ||
            IsDFViewIndexed<std::remove_cvref_t<Type>>::value ||
            IsDFSlice<std::remove_cvref_t<Type>>::value ||
            IsStdSpan<std::remove_cvref_t<Type>>::value;

    template<typename Type>
    concept DFValueRange = IsDFValueRangeV<Type> && std::ranges::input_range<Type>;

    template<typename Range, typename Value>
    concept FillCompatible =
            DFValueRange<Range> &&
            std::ranges::viewable_range<Range> &&
            std::ranges::output_range<std::views::all_t<Range>, Value const&>;

    template<typename Range, typename Function, typename Projection>
    concept ForEachCompatible =
            DFValueRange<Range> &&
            std::indirectly_unary_invocable<Function, std::projected<std::ranges::iterator_t<Range>, Projection>>;

    template<typename Range, typename Predicate, typename Projection>
    concept PredicateCompatible =
            DFValueRange<Range> &&
            std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<Range>, Projection>>;

    template<typename Range, typename Compare, typename Projection>
    concept SortedCompatible =
            DFValueRange<Range> &&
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
