// Filename: Extrema.inl
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_EXTREMA_INL
#define LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_EXTREMA_INL

#include <algorithm>
#include <concepts>
#include <functional>
#include <optional>
#include <ranges>
#include <type_traits>
#include <utility>

namespace lgz::act {

    template<lgz::internal::DFExpressionRange Range, typename Compare, typename Projection>
    [[nodiscard]] constexpr auto Min(Range&& range, Compare compare, Projection projection) -> std::optional<std::ranges::range_value_t<Range>>
    {
        using Expression = std::remove_cvref_t<Range>;
        using Value      = std::ranges::range_value_t<Range>;

        static_assert(Expression::IsForward, "lgz::act::Min requires a forward dataframe expression.");
        static_assert(Expression::template CanOrder<Compare, Projection>, "lgz::act::Min requires an ordering compatible with the projected dataframe expression element.");
        static_assert(std::copy_constructible<Value>, "lgz::act::Min requires a copy-constructible value type.");
        static_assert(std::constructible_from<Value, std::ranges::range_reference_t<Range>>,
                      "lgz::act::Min requires the value type to be constructible from the expression reference.");

        auto first = std::ranges::begin(range);
        auto last  = std::ranges::end(range);
        if(first == last) return std::nullopt;

        auto const result = std::ranges::min_element(first, last, std::move(compare), std::move(projection));
        return Value(*result);
    }

    template<lgz::internal::DFExpressionRange Range, typename Compare, typename Projection>
    [[nodiscard]] constexpr auto Max(Range&& range, Compare compare, Projection projection) -> std::optional<std::ranges::range_value_t<Range>>
    {
        using Expression = std::remove_cvref_t<Range>;
        using Value      = std::ranges::range_value_t<Range>;

        static_assert(Expression::IsForward, "lgz::act::Max requires a forward dataframe expression.");
        static_assert(Expression::template CanOrder<Compare, Projection>, "lgz::act::Max requires an ordering compatible with the projected dataframe expression element.");
        static_assert(std::copy_constructible<Value>, "lgz::act::Max requires a copy-constructible value type.");
        static_assert(std::constructible_from<Value, std::ranges::range_reference_t<Range>>,
                      "lgz::act::Max requires the value type to be constructible from the expression reference.");

        auto first = std::ranges::begin(range);
        auto last  = std::ranges::end(range);
        if(first == last) return std::nullopt;

        auto const result = std::ranges::max_element(first, last, std::move(compare), std::move(projection));
        return Value(*result);
    }

    template<lgz::internal::DFExpressionRange Range, typename Compare, typename Projection>
    [[nodiscard]] constexpr auto MinMax(Range&& range, Compare compare, Projection projection) -> std::optional<std::ranges::min_max_result<std::ranges::range_value_t<Range>>>
    {
        using Expression = std::remove_cvref_t<Range>;
        using Value      = std::ranges::range_value_t<Range>;

        static_assert(Expression::IsForward, "lgz::act::MinMax requires a forward dataframe expression.");
        static_assert(Expression::template CanOrder<Compare, Projection>, "lgz::act::MinMax requires an ordering compatible with the projected dataframe expression element.");
        static_assert(std::copy_constructible<Value>, "lgz::act::MinMax requires a copy-constructible value type.");
        static_assert(std::constructible_from<Value, std::ranges::range_reference_t<Range>>,
                      "lgz::act::MinMax requires the value type to be constructible from the expression reference.");

        auto first = std::ranges::begin(range);
        auto last  = std::ranges::end(range);
        if(first == last) return std::nullopt;

        auto const result = std::ranges::minmax_element(first, last, std::move(compare), std::move(projection));
        return std::ranges::min_max_result<Value>{Value(*result.min), Value(*result.max)};
    }

    namespace internal {

        /** @brief Terminal pipeline closure that evaluates `act::Min` on a dataframe expression. */
        class MinClosure
        {
        public:
            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, MinClosure)
            {
                return Min(std::forward<Input>(input));
            }
        };

        /** @brief Terminal pipeline closure that evaluates `act::Max` on a dataframe expression. */
        class MaxClosure
        {
        public:
            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, MaxClosure)
            {
                return Max(std::forward<Input>(input));
            }
        };

        /** @brief Terminal pipeline closure that evaluates `act::MinMax` on a dataframe expression. */
        class MinMaxClosure
        {
        public:
            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, MinMaxClosure)
            {
                return MinMax(std::forward<Input>(input));
            }
        };

    } // namespace internal

    [[nodiscard]] constexpr auto Min()
    {
        return internal::MinClosure{};
    }

    [[nodiscard]] constexpr auto Max()
    {
        return internal::MaxClosure{};
    }

    [[nodiscard]] constexpr auto MinMax()
    {
        return internal::MinMaxClosure{};
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_EXTREMA_INL
