// Filename: AlgorithmTraits.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_TRAITS_H
#define LUGIZMO_DATAFRAME_ALGORITHM_TRAITS_H

#include <ranges>
#include <type_traits>

#include "lugizmo/dataframe/algorithm/Expression.h"

namespace lgz {

    template<typename T, typename F, typename R, typename L>
    struct DataFrame;

} // namespace lgz

namespace lgz::internal {

    template<typename>
    struct IsDataFrame: std::false_type
    {
    };

    template<typename T, typename F, typename R, typename L>
    struct IsDataFrame<DataFrame<T, F, R, L>>: std::true_type
    {
    };

    template<typename Type>
    concept NotDataFrame = !IsDataFrame<std::remove_cvref_t<Type>>::value;

    template<typename Type>
    concept DFExpressionRange = std::ranges::view<std::remove_cvref_t<Type>> && std::ranges::input_range<Type> && requires(std::remove_reference_t<Type> const& expression) {
        typename std::remove_cvref_t<Type>::ExpressionTag;
        requires std::same_as<typename std::remove_cvref_t<Type>::ExpressionTag, DFExpressionTag>;
        { expression.Meta() } -> std::same_as<DFExpressionMeta const&>;
        { expression.MemoryResource() } -> std::same_as<std::pmr::memory_resource*>;
    };

} // namespace lgz::internal

#endif // LUGIZMO_DATAFRAME_ALGORITHM_TRAITS_H
