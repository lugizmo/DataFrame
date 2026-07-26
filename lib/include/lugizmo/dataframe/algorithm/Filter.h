// Filename: Filter.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_FILTER_H
#define LUGIZMO_DATAFRAME_ALGORITHM_FILTER_H

#include <ranges>
#include <type_traits>
#include <utility>

#include "lugizmo/dataframe/algorithm/AlgorithmTraits.h"
#include "lugizmo/dataframe/algorithm/Expression.h"

namespace lgz::view {

    /**
     * @brief Creates a lazy filtered view over a viewable range.
     * @details This overload filters range elements. Structural DataFrame filtering
     *          is a separate operation because it must select fields or records.
     */
    template<typename Range, typename Predicate>
    requires act::internal::DFExpressionRange<Range> &&
             std::ranges::viewable_range<Range> &&
             requires(Range&& range, Predicate predicate) {
                 std::views::all(std::forward<Range>(range)) | std::views::filter(std::move(predicate));
             }
    constexpr auto Filter(Range&& range, Predicate predicate)
    {
        auto const meta = range.Meta();
        auto filtered = std::views::all(std::forward<Range>(range)) | std::views::filter(std::move(predicate));
        return DFExpression(std::move(filtered), meta);
    }

    namespace internal {

        template<typename Predicate>
        class FilterClosure
        {
        public:
            explicit constexpr FilterClosure(Predicate predicate) : predicate(std::move(predicate)) {}

            template<typename Input>
            requires requires(Input&& input, Predicate const& predicate) { Filter(std::forward<Input>(input), predicate); }
            friend constexpr auto operator|(Input&& input, FilterClosure const& closure)
            {
                return Filter(std::forward<Input>(input), closure.predicate);
            }

        private:
            Predicate predicate;
        };

    } // namespace internal

    /**
     * @brief Binds a predicate for pipeline use: `range | Filter(predicate)`.
     */
    template<typename Predicate>
    constexpr auto Filter(Predicate predicate)
    {
        return internal::FilterClosure<std::decay_t<Predicate>>(std::move(predicate));
    }

} // namespace lgz::view

#endif // LUGIZMO_DATAFRAME_ALGORITHM_FILTER_H
