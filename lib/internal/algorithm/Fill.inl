// Filename: Fill.inl
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FILL_INL
#define LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FILL_INL

#include <algorithm>
#include <concepts>
#include <ranges>
#include <type_traits>
#include <utility>

#include "lugizmo/dataframe/algorithm/Expression.h"

namespace lgz::act {

    template<lgz::internal::DFExpressionRange Range, typename Value>
    constexpr auto Fill(Range&& range, Value const& value)
    {
        constexpr bool viewable   = std::ranges::viewable_range<Range>;
        constexpr bool assignable = std::ranges::output_range<Range, Value const&>;
        static_assert(viewable, "lgz::act::Fill requires a viewable dataframe expression.");
        static_assert(assignable, "lgz::act::Fill requires a mutable dataframe expression that accepts the assigned value.");

        if constexpr(viewable && assignable)
        {
            auto const meta   = range.Meta();
            auto       result = std::views::all(std::forward<Range>(range));

            std::ranges::fill(result, value);
            return DFExpression(std::move(result), meta);
        }
    }

    namespace internal {

        /**
         * @brief Stores a fill value for an eager mutation pipeline.
         * @tparam Value Stored fill value type.
         */
        template<typename Value>
        class FillClosure
        {
        public:
            explicit constexpr FillClosure(Value value) : value(std::move(value)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, FillClosure const& closure)
            {
                return Fill(std::forward<Input>(input), closure.value);
            }

        private:
            Value value;
        };

    } // namespace internal

    template<typename Value>
    constexpr auto Fill(Value&& value)
    {
        return internal::FillClosure<std::decay_t<Value>>(std::forward<Value>(value));
    }

} // namespace lgz::act

namespace lgz::view {

    template<lgz::internal::DFExpressionRange Range, typename Value>
    constexpr auto Fill(Range&& range, Value&& value)
    {
        using Stored = std::decay_t<Value>;

        constexpr bool viewable = std::ranges::viewable_range<Range>;
        static_assert(viewable, "lgz::view::Fill requires a viewable dataframe expression.");
        static_assert(std::copy_constructible<Stored>, "lgz::view::Fill requires a copy-constructible stored value.");

        if constexpr(viewable && std::copy_constructible<Stored>)
        {
            auto const meta = range.Meta();
            auto filled = std::views::all(std::forward<Range>(range)) |
                          std::views::transform([stored = Stored(std::forward<Value>(value))](auto&&) -> Stored { return stored; });
            return DFExpression(std::move(filled), meta);
        }
    }

    namespace internal {

        /**
         * @brief Stores a fill value for a lazy fill pipeline.
         * @tparam Value Stored fill value type.
         */
        template<typename Value>
        class FillClosure
        {
        public:
            explicit constexpr FillClosure(Value value) : value(std::move(value)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, FillClosure const& closure)
            {
                return Fill(std::forward<Input>(input), closure.value);
            }

        private:
            Value value;
        };

    } // namespace internal

    template<typename Value>
    constexpr auto Fill(Value&& value)
    {
        using Stored = std::decay_t<Value>;
        static_assert(std::copy_constructible<Stored>, "lgz::view::Fill requires a copy-constructible stored value.");
        return internal::FillClosure<Stored>(std::forward<Value>(value));
    }

} // namespace lgz::view

#endif // LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FILL_INL
