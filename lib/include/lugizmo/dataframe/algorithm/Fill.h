// Filename: Fill.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_FILL_H
#define LUGIZMO_DATAFRAME_ALGORITHM_FILL_H

#include <algorithm>
#include <concepts>
#include <ranges>
#include <type_traits>
#include <utility>

#include "lugizmo/dataframe/algorithm/AlgorithmTraits.h"
#include "lugizmo/dataframe/algorithm/Expression.h"

namespace lgz::act {

    /**
     * @brief Fills a mutable range and returns a safe view of the filled elements.
     * @details Lvalue non-view ranges are referenced. Views and temporary viewable
     *          ranges are retained according to `std::views::all` ownership rules.
     */
    template<typename Range, typename Value>
    requires internal::DFExpressionRange<Range>
    constexpr auto Fill(Range&& range, Value const& value)
    {
        using Expression = std::remove_cvref_t<Range>;
        static_assert(Expression::template CanAssign<Value>, "lgz::act::Fill requires a mutable dataframe expression that accepts the assigned value.");

        auto const meta = range.Meta();
        auto result = std::views::all(std::forward<Range>(range));
        std::ranges::fill(result, value);
        return DFExpression(std::move(result), meta);
    }

    namespace internal {

        template<typename Value>
        class FillClosure
        {
        public:
            explicit constexpr FillClosure(Value value) : value(std::move(value)) {}

            template<typename Input>
            requires requires(Input&& input, Value const& value) { Fill(std::forward<Input>(input), value); }
            friend constexpr auto operator|(Input&& input, FillClosure const& closure)
            {
                return Fill(std::forward<Input>(input), closure.value);
            }

        private:
            Value value;
        };

    } // namespace internal

    /**
     * @brief Binds a fill value for pipeline use: `range | Fill(value)`.
     */
    template<typename Value>
    constexpr auto Fill(Value&& value)
    {
        return internal::FillClosure<std::decay_t<Value>>(std::forward<Value>(value));
    }

} // namespace lgz::act

namespace lgz::view {

    /**
     * @brief Creates a lazy view that yields `value` once for every input element.
     * @details The source range is neither modified nor evaluated when the view is
     *          constructed. Each dereference returns a copy of the stored value.
     */
    template<typename Range, typename Value>
    requires act::internal::DFExpressionRange<Range> && std::ranges::viewable_range<Range> && std::copy_constructible<std::decay_t<Value>>
    constexpr auto Fill(Range&& range, Value&& value)
    {
        using Stored = std::decay_t<Value>;
        auto const meta = range.Meta();
        auto filled = std::views::all(std::forward<Range>(range)) |
                      std::views::transform([stored = Stored(std::forward<Value>(value))](auto&&) -> Stored { return stored; });
        return DFExpression(std::move(filled), meta);
    }

    namespace internal {

        template<typename Value>
        class FillClosure
        {
        public:
            explicit constexpr FillClosure(Value value) : value(std::move(value)) {}

            template<typename Input>
            requires requires(Input&& input, Value const& value) { Fill(std::forward<Input>(input), value); }
            friend constexpr auto operator|(Input&& input, FillClosure const& closure)
            {
                return Fill(std::forward<Input>(input), closure.value);
            }

        private:
            Value value;
        };

    } // namespace internal

    /**
     * @brief Binds a value for lazy pipeline use: `range | view::Fill(value)`.
     */
    template<typename Value>
    requires std::copy_constructible<std::decay_t<Value>>
    constexpr auto Fill(Value&& value)
    {
        return internal::FillClosure<std::decay_t<Value>>(std::forward<Value>(value));
    }

} // namespace lgz::view

#endif // LUGIZMO_DATAFRAME_ALGORITHM_FILL_H
