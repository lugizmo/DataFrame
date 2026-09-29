// Filename: Fill.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_FILL_H
#define LUGIZMO_DATAFRAME_ALGORITHM_FILL_H

#include "AlgorithmTraits.h"

namespace lgz::act {

    /**
     * @brief   Fills a mutable range and returns a safe view of the filled elements.
     * @details Lvalue non-view ranges are referenced. Views and temporary viewable
     *          ranges are retained according to `std::views::all` ownership rules.
     *
     * @code{.cpp}
     * auto direct = act::Fill(df | view::Field(0), 0);
     * auto piped  = df | view::Field(0) | act::Fill(0);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Value>
    constexpr auto Fill(Range&& range, Value const& value);

    /**
     * @brief Binds a fill value for pipeline use: `range | Fill(value)`.
     *
     * @code{.cpp}
     * auto filled = df | view::Field(0) | act::Fill(0);
     * @endcode
     */
    template<typename Value>
    constexpr auto Fill(Value&& value);

} // namespace lgz::act

namespace lgz::view {

    /**
     * @brief   Creates a lazy view that yields `value` once for every input element.
     * @details The source range is neither modified nor evaluated when the view is
     *          constructed. Each dereference returns a copy of the stored value.
     *
     * @code{.cpp}
     * auto direct = view::Fill(df | view::Field(0), 0);
     * auto piped  = df | view::Field(0) | view::Fill(0);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Value>
    constexpr auto Fill(Range&& range, Value&& value);

    /**
     * @brief Binds a value for lazy pipeline use: `range | view::Fill(value)`.
     *
     * @code{.cpp}
     * auto zeros = df | view::Field(0) | view::Fill(0);
     * @endcode
     */
    template<typename Value>
    constexpr auto Fill(Value&& value);

} // namespace lgz::view

#include "internal/algorithm/Fill.inl"

#endif // LUGIZMO_DATAFRAME_ALGORITHM_FILL_H
