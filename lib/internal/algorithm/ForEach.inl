// Filename: ForEach.inl
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FOR_EACH_INL
#define LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FOR_EACH_INL

#include <algorithm>
#include <functional>
#include <ranges>
#include <utility>

namespace lgz::act {

    template<lgz::internal::DFExpressionRange Range, typename Function, typename Projection>
    constexpr auto ForEach(Range&& range, Function function, Projection projection)
    {
        static_assert(std::indirectly_unary_invocable<Function, std::projected<std::ranges::iterator_t<Range>, Projection>>,
                      "lgz::act::ForEach requires a function invocable with the projected dataframe expression element.");

        return std::ranges::for_each(std::forward<Range>(range), std::move(function), std::move(projection));
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FOR_EACH_INL
