// Filename: Filter.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_FILTER_H
#define LUGIZMO_DATAFRAME_ALGORITHM_FILTER_H

#include <ranges>
#include <utility>

namespace lgz::view {

    /**
     * @brief Creates a lazy filtered view over a viewable range.
     * @details This overload filters range elements. Structural DataFrame filtering
     *          is a separate operation because it must select fields or records.
     */
    template<std::ranges::viewable_range Range, typename Predicate>
    requires requires(Range&& range, Predicate predicate) { std::forward<Range>(range) | std::views::filter(std::move(predicate)); }
    constexpr auto Filter(Range&& range, Predicate predicate)
    {
        return std::forward<Range>(range) | std::views::filter(std::move(predicate));
    }

    /**
     * @brief Binds a predicate for pipeline use: `range | Filter(predicate)`.
     */
    template<typename Predicate>
    constexpr auto Filter(Predicate predicate)
    {
        return std::views::filter(std::move(predicate));
    }

} // namespace lgz::view

#endif // LUGIZMO_DATAFRAME_ALGORITHM_FILTER_H
