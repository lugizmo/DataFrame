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

namespace lgz {

    template<typename T, typename F, typename R, typename L>
    struct DataFrame;

} // namespace lgz

namespace lgz::act {

    /**
     * @brief Fills a mutable range and returns a safe view of the filled elements.
     * @details Lvalue non-view ranges are referenced. Views and temporary viewable
     *          ranges are retained according to `std::views::all` ownership rules.
     */
    template<std::ranges::viewable_range Range, typename Value>
    requires std::ranges::output_range<std::views::all_t<Range>, Value const&>
    constexpr auto Fill(Range&& range, Value const& value)
    {
        auto result = std::views::all(std::forward<Range>(range));
        std::ranges::fill(result, value);
        return result;
    }

    /**
     * @brief Fills every DataFrame value in physical storage order.
     * @return A mutable view over all filled values.
     */
    template<typename T, typename F, typename R, typename L, typename Value>
    requires requires(DataFrame<T, F, R, L>& dataframe, Value const& value) {  Fill(dataframe.Values(), value); }
    constexpr auto Fill(DataFrame<T, F, R, L>& dataframe, Value const& value)
    {
        return Fill(dataframe.Values(), value);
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
     * @brief Binds a value for lazy pipeline use: `range | view::Fill(value)`.
     */
    template<typename Value>
    requires std::copy_constructible<std::decay_t<Value>>
    constexpr auto Fill(Value&& value)
    {
        using Stored = std::decay_t<Value>;
        return std::views::transform(
                [stored = Stored(std::forward<Value>(value))](auto&&) -> Stored { return stored; });
    }

    /**
     * @brief Creates a lazy view that yields `value` once for every input element.
     * @details The source range is neither modified nor evaluated when the view is
     *          constructed. Each dereference returns a copy of the stored value.
     */
    template<std::ranges::viewable_range Range, typename Value>
    requires std::copy_constructible<std::decay_t<Value>>
    constexpr auto Fill(Range&& range, Value&& value)
    {
        return std::forward<Range>(range) | Fill(std::forward<Value>(value));
    }

} // namespace lgz::view

#endif // LUGIZMO_DATAFRAME_ALGORITHM_FILL_H
