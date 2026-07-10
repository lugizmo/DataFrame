// Filename: Extrema.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_EXTREMA_H
#define LUGIZMO_DATAFRAME_ALGORITHM_EXTREMA_H

#include <algorithm>
#include <concepts>
#include <functional>
#include <optional>
#include <ranges>
#include <utility>

#include "lugizmo/dataframe/algorithm/AlgorithmTraits.h"

namespace lgz::act {

    /**
     * @brief Returns the minimum element value of a range, or an empty optional for an empty range.
     * @details The returned value is copied from the selected element. Use views or slices to choose
     *          the dataframe region before calling this terminal action.
     */
    template<typename Range, typename Compare = std::ranges::less, typename Projection = std::identity>
    requires internal::ExtremaCompatible<Range, Compare, Projection>
    [[nodiscard]] constexpr auto Min(Range&& range, Compare compare = {}, Projection projection = {})
            -> std::optional<std::ranges::range_value_t<Range>>
    {
        auto first = std::ranges::begin(range);
        auto last  = std::ranges::end(range);
        if(first == last) return std::nullopt;

        auto const result = std::ranges::min_element(first, last, std::move(compare), std::move(projection));
        return std::ranges::range_value_t<Range>(*result);
    }

    /**
     * @brief Returns the maximum element value of a range, or an empty optional for an empty range.
     * @details The returned value is copied from the selected element. Use views or slices to choose
     *          the dataframe region before calling this terminal action.
     */
    template<typename Range, typename Compare = std::ranges::less, typename Projection = std::identity>
    requires internal::ExtremaCompatible<Range, Compare, Projection>
    [[nodiscard]] constexpr auto Max(Range&& range, Compare compare = {}, Projection projection = {})
            -> std::optional<std::ranges::range_value_t<Range>>
    {
        auto first = std::ranges::begin(range);
        auto last  = std::ranges::end(range);
        if(first == last) return std::nullopt;

        auto const result = std::ranges::max_element(first, last, std::move(compare), std::move(projection));
        return std::ranges::range_value_t<Range>(*result);
    }

    /**
     * @brief Returns the minimum and maximum element values of a range.
     * @details Empty ranges return an empty optional. Non-empty ranges return copies
     *          of both selected elements in a standard `min_max_result`.
     */
    template<typename Range, typename Compare = std::ranges::less, typename Projection = std::identity>
    requires internal::ExtremaCompatible<Range, Compare, Projection>
    [[nodiscard]] constexpr auto MinMax(Range&& range, Compare compare = {}, Projection projection = {})
            -> std::optional<std::ranges::min_max_result<std::ranges::range_value_t<Range>>>
    {
        auto first = std::ranges::begin(range);
        auto last  = std::ranges::end(range);
        if(first == last) return std::nullopt;

        auto const result = std::ranges::minmax_element(first, last, std::move(compare), std::move(projection));
        using Value       = std::ranges::range_value_t<Range>;
        return std::ranges::min_max_result<Value>{Value(*result.min), Value(*result.max)};
    }

    namespace internal {

        class MinClosure
        {
        public:
            template<typename Input>
            requires requires(Input&& input) { Min(std::forward<Input>(input)); }
            friend constexpr auto operator|(Input&& input, MinClosure)
            {
                return Min(std::forward<Input>(input));
            }
        };

        class MaxClosure
        {
        public:
            template<typename Input>
            requires requires(Input&& input) { Max(std::forward<Input>(input)); }
            friend constexpr auto operator|(Input&& input, MaxClosure)
            {
                return Max(std::forward<Input>(input));
            }
        };

        class MinMaxClosure
        {
        public:
            template<typename Input>
            requires requires(Input&& input) { MinMax(std::forward<Input>(input)); }
            friend constexpr auto operator|(Input&& input, MinMaxClosure)
            {
                return MinMax(std::forward<Input>(input));
            }
        };

    } // namespace internal

    /**
     * @brief Creates a terminal pipeline action: `range | Min()`.
     */
    [[nodiscard]] constexpr auto Min()
    {
        return internal::MinClosure{};
    }

    /**
     * @brief Creates a terminal pipeline action: `range | Max()`.
     */
    [[nodiscard]] constexpr auto Max()
    {
        return internal::MaxClosure{};
    }

    /**
     * @brief Creates a terminal pipeline action: `range | MinMax()`.
     */
    [[nodiscard]] constexpr auto MinMax()
    {
        return internal::MinMaxClosure{};
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_ALGORITHM_EXTREMA_H
