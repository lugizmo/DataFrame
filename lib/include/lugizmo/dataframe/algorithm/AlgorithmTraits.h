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

namespace lgz::act::internal {

    template<typename>
    struct IsDataFrame: std::false_type
    {
    };

    template<typename T, typename F, typename R, typename L>
    struct IsDataFrame<DataFrame<T, F, R, L>>: std::true_type
    {
    };

    template<typename Type>
    inline constexpr bool IsDataFrameV = IsDataFrame<std::remove_cvref_t<Type>>::value;

    template<typename Type>
    concept NotDataFrame = !IsDataFrameV<Type>;

    template<typename>
    struct IsDFExpression: std::false_type
    {
    };

    template<typename View>
    struct IsDFExpression<DFExpression<View>>: std::true_type
    {
    };

    template<typename Type>
    concept DFExpressionRange = IsDFExpression<std::remove_cvref_t<Type>>::value && std::ranges::input_range<Type>;

} // namespace lgz::act::internal

#endif // LUGIZMO_DATAFRAME_ALGORITHM_TRAITS_H
