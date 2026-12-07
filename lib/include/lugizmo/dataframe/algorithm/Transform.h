// Filename: Transform.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_TRANSFORM_H
#define LUGIZMO_DATAFRAME_ALGORITHM_TRANSFORM_H

#include <functional>

#include "AlgorithmTraits.h"

namespace lgz::view {

    /**
     * @brief Creates a lazy transformed expression.
     * @details The source expression is neither modified nor evaluated when the
     *          adaptor is created. Each dereference applies `projection` to the
     *          selected element and then invokes `function` with the projected value.
     *
     * @code{.cpp}
     * auto twice  = [](auto const value) { return value * 2; };
     * auto direct = view::Transform(df | view::Field(0), twice);
     * auto piped  = df | view::Field(0) | view::Transform(twice);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Function, typename Projection = std::identity>
    constexpr auto Transform(Range&& range, Function function, Projection projection = {});

    /**
     * @brief Binds a transform function and optional projection for pipeline use.
     *
     * @code{.cpp}
     * auto transformed = df | view::Field(0) | view::Transform([](auto const value) { return value * 2; });
     * @endcode
     */
    template<typename Function, typename Projection = std::identity>
    requires (!std::ranges::range<std::remove_cvref_t<Function>>)
    constexpr auto Transform(Function function, Projection projection = {});

} // namespace lgz::view

#include "internal/algorithm/Transform.inl"

#endif // LUGIZMO_DATAFRAME_ALGORITHM_TRANSFORM_H
