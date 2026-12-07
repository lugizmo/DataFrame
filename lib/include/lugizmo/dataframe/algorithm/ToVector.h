// Filename: ToVector.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_TO_VECTOR_H
#define LUGIZMO_DATAFRAME_ALGORITHM_TO_VECTOR_H

#include <memory_resource>
#include <ranges>
#include <vector>

#include "AlgorithmTraits.h"

namespace lgz::act {

    /**
     * @brief Copies a one-dimensional dataframe expression into a PMR vector.
     * @details This is the current value-expression allocation boundary. Structural
     *          DataFrame materialization will be added once expressions carry field,
     *          record, shape, and key metadata. A null resource pointer inherits
     *          the expression resource. Indexed entry copies retain reference members.
     *
     * @code{.cpp}
     * auto direct = act::ToVector(df | view::Field(0), &resource);
     * auto piped  = df | view::Field(0) | act::ToVector(&resource);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range>
    [[nodiscard]] auto ToVector(Range&& range, std::pmr::memory_resource* memoryResource) -> std::pmr::vector<std::ranges::range_value_t<Range>>;

    /**
     * @brief Copies a one-dimensional dataframe expression using an explicit PMR resource.
     *
     * @code{.cpp}
     * auto direct = act::ToVector(df | view::Field(0), resource);
     * auto piped  = df | view::Field(0) | act::ToVector(resource);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range>
    [[nodiscard]] auto ToVector(Range&& range, std::pmr::memory_resource& memoryResource) -> std::pmr::vector<std::ranges::range_value_t<Range>>;

    /**
     * @brief Copies a one-dimensional dataframe expression using its carried memory resource.
     *
     * @code{.cpp}
     * auto direct = act::ToVector(df | view::Field(0));
     * auto piped  = df | view::Field(0) | act::ToVector();
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range>
    [[nodiscard]] auto ToVector(Range&& range) -> std::pmr::vector<std::ranges::range_value_t<Range>>;

    /**
     * @brief Creates a terminal pipeline action using the expression's memory resource.
     *
     * @code{.cpp}
     * auto values = df | view::Field(0) | act::ToVector();
     * @endcode
     */
    [[nodiscard]] constexpr auto ToVector();

    /**
     * @brief Creates a terminal pipeline action using an explicit memory-resource pointer.
     *
     * @code{.cpp}
     * auto values = df | view::Field(0) | act::ToVector(&resource);
     * @endcode
     */
    [[nodiscard]] constexpr auto ToVector(std::pmr::memory_resource* memoryResource);

    /**
     * @brief Creates a terminal pipeline action using an explicit memory resource.
     *
     * @code{.cpp}
     * auto values = df | view::Field(0) | act::ToVector(resource);
     * @endcode
     */
    [[nodiscard]] constexpr auto ToVector(std::pmr::memory_resource& memoryResource);

} // namespace lgz::act

#include "internal/algorithm/ToVector.inl"

#endif // LUGIZMO_DATAFRAME_ALGORITHM_TO_VECTOR_H
