// Filename: Extrema.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_EXTREMA_H
#define LUGIZMO_DATAFRAME_ALGORITHM_EXTREMA_H

#include <algorithm>
#include <functional>
#include <optional>
#include <ranges>

#include "AlgorithmTraits.h"

namespace lgz::act {

    /**
     * @brief   Returns the minimum element value of a range, or an empty optional for an empty range.
     * @details The returned value is copied from the selected element. Use views or slices to choose
     *          the dataframe region before calling this terminal action.
     *
     * @code{.cpp}
     * auto direct = act::Min(df | view::Field(0));
     * auto piped  = df | view::Field(0) | act::Min();
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Compare = std::ranges::less, typename Projection = std::identity>
    [[nodiscard]]
    constexpr auto Min(Range&& range, Compare compare = {}, Projection projection = {}) -> std::optional<std::ranges::range_value_t<Range>>;

    /**
     * @brief   Returns the maximum element value of a range, or an empty optional for an empty range.
     * @details The returned value is copied from the selected element. Use views or slices to choose
     *          the dataframe region before calling this terminal action.
     *
     * @code{.cpp}
     * auto direct = act::Max(df | view::Field(0));
     * auto piped  = df | view::Field(0) | act::Max();
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Compare = std::ranges::less, typename Projection = std::identity>
    [[nodiscard]]
    constexpr auto Max(Range&& range, Compare compare = {}, Projection projection = {}) -> std::optional<std::ranges::range_value_t<Range>>;

    /**
     * @brief   Returns the minimum and maximum element values of a range.
     * @details Empty ranges return an empty optional. Non-empty ranges return copies
     *          of both selected elements in a standard `min_max_result`.
     *
     * @code{.cpp}
     * auto direct = act::MinMax(df | view::Field(0));
     * auto piped  = df | view::Field(0) | act::MinMax();
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Compare = std::ranges::less, typename Projection = std::identity>
    [[nodiscard]]
    constexpr auto MinMax(Range&& range, Compare compare = {}, Projection projection = {}) -> std::optional<std::ranges::min_max_result<std::ranges::range_value_t<Range>>>;

    /**
     * @brief Creates a terminal pipeline action: `range | Min()`.
     *
     * @code{.cpp}
     * auto minimum = df | view::Field(0) | act::Min();
     * @endcode
     */
    template<typename Compare = std::ranges::less, typename Projection = std::identity>
    requires (!std::ranges::range<std::remove_cvref_t<Compare>>)
    [[nodiscard]] constexpr auto Min(Compare compare = {}, Projection projection = {});

    /**
     * @brief Creates a terminal pipeline action: `range | Max()`.
     *
     * @code{.cpp}
     * auto maximum = df | view::Field(0) | act::Max();
     * @endcode
     */
    template<typename Compare = std::ranges::less, typename Projection = std::identity>
    requires (!std::ranges::range<std::remove_cvref_t<Compare>>)
    [[nodiscard]] constexpr auto Max(Compare compare = {}, Projection projection = {});

    /**
     * @brief Creates a terminal pipeline action: `range | MinMax()`.
     *
     * @code{.cpp}
     * auto extrema = df | view::Field(0) | act::MinMax();
     * @endcode
     */
    template<typename Compare = std::ranges::less, typename Projection = std::identity>
    requires (!std::ranges::range<std::remove_cvref_t<Compare>>)
    [[nodiscard]] constexpr auto MinMax(Compare compare = {}, Projection projection = {});

} // namespace lgz::act

#include "internal/algorithm/Extrema.inl"

#endif // LUGIZMO_DATAFRAME_ALGORITHM_EXTREMA_H
