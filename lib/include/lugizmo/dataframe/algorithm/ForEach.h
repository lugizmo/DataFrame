// Filename: ForEach.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_FOR_EACH_H
#define LUGIZMO_DATAFRAME_ALGORITHM_FOR_EACH_H

#include <functional>

#include "AlgorithmTraits.h"

namespace lgz::act {

    /**
     * @brief  Applies `function` to each projected element in range order.
     * @return Standard `std::ranges::for_each` result containing the final iterator and the moved function object.
     *
     * @code{.cpp}
     * act::ForEach(df | view::Field(0), [](auto& value) { value *= 2; });
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Function, typename Projection = std::identity>
    constexpr auto ForEach(Range&& range, Function function, Projection projection = {});

    /**
     * @brief Executes ForEach immediately and returns an expression for chaining.
     * @details Unlike the direct call, the pipeline form discards the standard
     *          iterator/function result. The source dataframe must remain alive.
     */
    template<typename Function, typename Projection = std::identity>
    requires (!std::ranges::range<std::remove_cvref_t<Function>>)
    constexpr auto ForEach(Function function, Projection projection = {});

} // namespace lgz::act

#include "internal/algorithm/ForEach.inl"

#endif // LUGIZMO_DATAFRAME_ALGORITHM_FOR_EACH_H
