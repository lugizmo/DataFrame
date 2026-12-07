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
        using Value = std::ranges::range_value_t<Range>;

        // type check
        constexpr bool forward       = std::ranges::forward_range<Range>;
        constexpr bool copyable      = std::copy_constructible<Value>;
        constexpr bool constructible = std::constructible_from<Value, std::ranges::range_reference_t<Range>>;
        constexpr bool ordered       = requires {
            requires std::indirect_strict_weak_order<Compare, std::projected<std::ranges::iterator_t<Range>, Projection>,
                                                     std::projected<std::ranges::iterator_t<Range>, Projection>>;
        };

        static_assert(forward, "lgz::act::Min requires a forward dataframe expression.");
        static_assert(ordered, "lgz::act::Min requires an ordering compatible with the projected dataframe expression element.");
        static_assert(copyable, "lgz::act::Min requires a copy-constructible value type.");
        static_assert(constructible, "lgz::act::Min requires the value type to be constructible from the expression reference.");

        // implementation
        if constexpr(forward && ordered && copyable && constructible)
        {
            auto first = std::ranges::begin(range);
            auto last = std::ranges::end(range);
            if(first == last) return std::nullopt;

            auto const result = std::ranges::min_element(first, last, std::move(compare), std::move(projection));
            return Value(*result);
        }
    }

    template<lgz::internal::DFExpressionRange Range, typename Compare, typename Projection>
    [[nodiscard]] constexpr auto Max(Range&& range, Compare compare, Projection projection) -> std::optional<std::ranges::range_value_t<Range>>
    {
        using Value = std::ranges::range_value_t<Range>;

        // type check
        constexpr bool forward       = std::ranges::forward_range<Range>;
        constexpr bool copyable      = std::copy_constructible<Value>;
        constexpr bool constructible = std::constructible_from<Value, std::ranges::range_reference_t<Range>>;
        constexpr bool ordered       = requires {
            requires std::indirect_strict_weak_order<Compare, std::projected<std::ranges::iterator_t<Range>, Projection>,
                                                     std::projected<std::ranges::iterator_t<Range>, Projection>>;
        };

        static_assert(forward, "lgz::act::Max requires a forward dataframe expression.");
        static_assert(ordered, "lgz::act::Max requires an ordering compatible with the projected dataframe expression element.");
        static_assert(copyable, "lgz::act::Max requires a copy-constructible value type.");
        static_assert(constructible, "lgz::act::Max requires the value type to be constructible from the expression reference.");

        // implementation
        if constexpr(forward && ordered && copyable && constructible)
        {
            auto first = std::ranges::begin(range);
            auto last = std::ranges::end(range);
            if(first == last) return std::nullopt;

            auto const result = std::ranges::max_element(first, last, std::move(compare), std::move(projection));
            return Value(*result);
        }
    }

    template<lgz::internal::DFExpressionRange Range, typename Compare, typename Projection>
    [[nodiscard]] constexpr auto MinMax(Range&& range, Compare compare, Projection projection) -> std::optional<std::ranges::min_max_result<std::ranges::range_value_t<Range>>>
    {
        using Value = std::ranges::range_value_t<Range>;

        // type check
        constexpr bool forward       = std::ranges::forward_range<Range>;
        constexpr bool copyable      = std::copy_constructible<Value>;
        constexpr bool constructible = std::constructible_from<Value, std::ranges::range_reference_t<Range>>;
        constexpr bool ordered       = requires {
            requires std::indirect_strict_weak_order<Compare, std::projected<std::ranges::iterator_t<Range>, Projection>,
                                                     std::projected<std::ranges::iterator_t<Range>, Projection>>;
        };

        static_assert(forward, "lgz::act::MinMax requires a forward dataframe expression.");
        static_assert(ordered, "lgz::act::MinMax requires an ordering compatible with the projected dataframe expression element.");
        static_assert(copyable, "lgz::act::MinMax requires a copy-constructible value type.");
        static_assert(constructible, "lgz::act::MinMax requires the value type to be constructible from the expression reference.");

        // implementation
        if constexpr(forward && ordered && copyable && constructible)
        {
            auto first = std::ranges::begin(range);
            auto last = std::ranges::end(range);
            if(first == last) return std::nullopt;

            auto const result = std::ranges::minmax_element(first, last, std::move(compare), std::move(projection));
            return std::ranges::min_max_result<Value>{Value(*result.min), Value(*result.max)};
        }
    }

    namespace internal {

        /** @brief Terminal pipeline closure that evaluates `act::Min` on a dataframe expression. */
        template<typename Compare, typename Projection>
        class MinClosure
        {
            Compare compare;
            Projection projection;

        public:
            constexpr MinClosure(Compare compare, Projection projection) : compare(std::move(compare)), projection(std::move(projection)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, MinClosure const& closure)
            {
                return Min(std::forward<Input>(input), closure.compare, closure.projection);
            }
        };

        /** @brief Terminal pipeline closure that evaluates `act::Max` on a dataframe expression. */
        template<typename Compare, typename Projection>
        class MaxClosure
        {
            Compare compare;
            Projection projection;

        public:
            constexpr MaxClosure(Compare compare, Projection projection) : compare(std::move(compare)), projection(std::move(projection)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, MaxClosure const& closure)
            {
                return Max(std::forward<Input>(input), closure.compare, closure.projection);
            }
        };

        /** @brief Terminal pipeline closure that evaluates `act::MinMax` on a dataframe expression. */
        template<typename Compare, typename Projection>
        class MinMaxClosure
        {
            Compare compare;
            Projection projection;

        public:
            constexpr MinMaxClosure(Compare compare, Projection projection) : compare(std::move(compare)), projection(std::move(projection)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, MinMaxClosure const& closure)
            {
                return MinMax(std::forward<Input>(input), closure.compare, closure.projection);
            }
        };

    } // namespace internal

    template<typename Compare, typename Projection>
    requires (!std::ranges::range<std::remove_cvref_t<Compare>>)
    [[nodiscard]] constexpr auto Min(Compare compare, Projection projection)
    {
        return internal::MinClosure<Compare, Projection>(std::move(compare), std::move(projection));
    }

    template<typename Compare, typename Projection>
    requires (!std::ranges::range<std::remove_cvref_t<Compare>>)
    [[nodiscard]] constexpr auto Max(Compare compare, Projection projection)
    {
        return internal::MaxClosure<Compare, Projection>(std::move(compare), std::move(projection));
    }

    template<typename Compare, typename Projection>
    requires (!std::ranges::range<std::remove_cvref_t<Compare>>)
    [[nodiscard]] constexpr auto MinMax(Compare compare, Projection projection)
    {
        return internal::MinMaxClosure<Compare, Projection>(std::move(compare), std::move(projection));
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_EXTREMA_INL
