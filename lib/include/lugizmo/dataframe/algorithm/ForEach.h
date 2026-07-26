// Filename: ForEach.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_FOR_EACH_H
#define LUGIZMO_DATAFRAME_ALGORITHM_FOR_EACH_H

#include <algorithm>
#include <functional>
#include <ranges>
#include <utility>

#include "lugizmo/dataframe/algorithm/AlgorithmTraits.h"

namespace lgz::act {

    /**
     * @brief  Applies `function` to each projected element in range order.
     * @return Standard `std::ranges::for_each` result containing the final iterator and the moved function object.
     */
    template<typename Range, typename Function, typename Projection = std::identity>
    requires internal::DFExpressionRange<Range>
    constexpr auto ForEach(Range&& range, Function function, Projection projection = {})
    {
        static_assert(std::indirectly_unary_invocable<Function, std::projected<std::ranges::iterator_t<Range>, Projection>>,
                      "lgz::act::ForEach requires a function invocable with the projected dataframe expression element.");

        return std::ranges::for_each(std::forward<Range>(range), std::move(function), std::move(projection));
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_ALGORITHM_FOR_EACH_H
