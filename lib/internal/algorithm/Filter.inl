// Filename: Filter.inl
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FILTER_INL
#define LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FILTER_INL

#include <ranges>
#include <type_traits>
#include <utility>

#include "lugizmo/dataframe/algorithm/Expression.h"

namespace lgz::view {

    template<lgz::internal::DFExpressionRange Range, typename Predicate>
    constexpr auto Filter(Range&& range, Predicate predicate)
    {
        constexpr bool filterable = requires(Range&& source, Predicate candidate) { std::views::all(std::forward<Range>(source)) | std::views::filter(std::move(candidate)); };
        static_assert(filterable, "lgz::view::Filter requires a viewable dataframe expression and a compatible predicate.");

        if constexpr(filterable)
        {
            auto const meta     = range.Meta();
            auto       filtered = std::views::all(std::forward<Range>(range)) | std::views::filter(std::move(predicate));
            return DFExpression(std::move(filtered), meta);
        }
    }

    namespace internal {

        /**
         * @brief Stores a filter predicate for pipeline use.
         * @details Owns the predicate until an expression is supplied through
         *          `expression | view::Filter(predicate)`, then copies it into the
         *          resulting lazy filter expression.
         * @tparam Predicate Stored predicate type.
         */
        template<typename Predicate>
        class FilterClosure
        {
        public:
            explicit constexpr FilterClosure(Predicate predicate) : predicate(std::move(predicate)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, FilterClosure const& closure)
            {
                return Filter(std::forward<Input>(input), closure.predicate);
            }

        private:
            Predicate predicate;
        };

    } // namespace internal

    template<typename Predicate>
    constexpr auto Filter(Predicate predicate)
    {
        return internal::FilterClosure<std::decay_t<Predicate>>(std::move(predicate));
    }

} // namespace lgz::view

#endif // LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FILTER_INL
