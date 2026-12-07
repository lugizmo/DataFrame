// Filename: Filter.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_FILTER_H
#define LUGIZMO_DATAFRAME_ALGORITHM_FILTER_H

#include "AlgorithmTraits.h"

namespace lgz::view {

    /**
     * @brief   Creates a lazy filtered view over a viewable range.
     * @details This overload filters range elements. Structural DataFrame filtering
     *          is a separate operation because it must select fields or records.
     * @pre Modifying an element through the filtered view must leave that
     *      element satisfying the predicate.
     * @warning Structural changes to the source invalidate the expression.
     *
     * @code{.cpp}
     * auto positive = [](auto const value) { return value > 0; };
     * auto direct   = view::Filter(df | view::Field(0), positive);
     * auto piped    = df | view::Field(0) | view::Filter(positive);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Predicate>
    constexpr auto Filter(Range&& range, Predicate predicate);

    /**
     * @brief Binds a predicate for pipeline use: `range | Filter(predicate)`.
     * @details The resulting view has the same mutation and invalidation
     *          requirements as the direct Filter overload.
     *
     * @code{.cpp}
     * auto positive = [](auto const value) { return value > 0; };
     * auto selected = df | view::Field(0) | view::Filter(positive);
     * @endcode
     */
    template<typename Predicate>
    constexpr auto Filter(Predicate predicate);

} // namespace lgz::view

#include "internal/algorithm/Filter.inl"

#endif // LUGIZMO_DATAFRAME_ALGORITHM_FILTER_H
