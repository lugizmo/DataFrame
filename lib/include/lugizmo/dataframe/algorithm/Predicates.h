// Filename: Predicates.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_PREDICATES_H
#define LUGIZMO_DATAFRAME_ALGORITHM_PREDICATES_H

#include <functional>
#include <ranges>
#include <type_traits>

#include "AlgorithmTraits.h"

namespace lgz::act {

    /**
     * @brief Returns whether every projected element satisfies `predicate`.
     *
     * @code{.cpp}
     * auto positive = [](auto const value) { return value > 0; };
     * auto direct   = act::AllOf(df | view::Field(0), positive);
     * auto piped    = df | view::Field(0) | act::AllOf(positive);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Predicate, typename Projection = std::identity>
    [[nodiscard]] constexpr auto AllOf(Range&& range, Predicate predicate, Projection projection = {}) -> bool;

    /**
     * @brief Returns whether any projected element satisfies `predicate`.
     *
     * @code{.cpp}
     * auto negative = [](auto const value) { return value < 0; };
     * auto direct   = act::AnyOf(df | view::Field(0), negative);
     * auto piped    = df | view::Field(0) | act::AnyOf(negative);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Predicate, typename Projection = std::identity>
    [[nodiscard]] constexpr auto AnyOf(Range&& range, Predicate predicate, Projection projection = {}) -> bool;

    /**
     * @brief Returns whether no projected element satisfies `predicate`.
     *
     * @code{.cpp}
     * auto missing = [](auto const value) { return value < 0; };
     * auto direct  = act::NoneOf(df | view::Field(0), missing);
     * auto piped   = df | view::Field(0) | act::NoneOf(missing);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Predicate, typename Projection = std::identity>
    [[nodiscard]] constexpr auto NoneOf(Range&& range, Predicate predicate, Projection projection = {}) -> bool;

    /**
     * @brief Returns whether the projected range is sorted according to `compare`.
     *
     * @code{.cpp}
     * auto direct = act::IsSorted(df | view::Field(0));
     * auto piped  = df | view::Field(0) | act::IsSorted();
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Compare = std::ranges::less, typename Projection = std::identity>
    [[nodiscard]] constexpr auto IsSorted(Range&& range, Compare compare = {}, Projection projection = {}) -> bool;

    /**
     * @brief Binds a predicate for terminal pipeline use: `range | AllOf(predicate)`.
     *
     * @code{.cpp}
     * auto positive = [](auto const value) { return value > 0; };
     * auto result   = df | view::Field(0) | act::AllOf(positive);
     * @endcode
     */
    template<lgz::internal::NotDataFrame Predicate, typename Projection = std::identity>
    requires (!std::ranges::range<std::remove_cvref_t<Predicate>>)
    [[nodiscard]] constexpr auto AllOf(Predicate predicate, Projection projection = {});

    /**
     * @brief Binds a predicate for terminal pipeline use: `range | AnyOf(predicate)`.
     *
     * @code{.cpp}
     * auto negative = [](auto const value) { return value < 0; };
     * auto result   = df | view::Field(0) | act::AnyOf(negative);
     * @endcode
     */
    template<lgz::internal::NotDataFrame Predicate, typename Projection = std::identity>
    requires (!std::ranges::range<std::remove_cvref_t<Predicate>>)
    [[nodiscard]] constexpr auto AnyOf(Predicate predicate, Projection projection = {});

    /**
     * @brief Binds a predicate for terminal pipeline use: `range | NoneOf(predicate)`.
     *
     * @code{.cpp}
     * auto missing = [](auto const value) { return value < 0; };
     * auto result  = df | view::Field(0) | act::NoneOf(missing);
     * @endcode
     */
    template<lgz::internal::NotDataFrame Predicate, typename Projection = std::identity>
    requires (!std::ranges::range<std::remove_cvref_t<Predicate>>)
    [[nodiscard]] constexpr auto NoneOf(Predicate predicate, Projection projection = {});

    /**
     * @brief Creates a terminal pipeline action: `range | IsSorted()`.
     *
     * @code{.cpp}
     * auto sorted = df | view::Field(0) | act::IsSorted();
     * @endcode
     */
    template<typename Compare = std::ranges::less, typename Projection = std::identity>
    requires (!std::ranges::range<std::remove_cvref_t<Compare>>)
    [[nodiscard]] constexpr auto IsSorted(Compare compare = {}, Projection projection = {});

} // namespace lgz::act

#include "internal/algorithm/Predicates.inl"

#endif // LUGIZMO_DATAFRAME_ALGORITHM_PREDICATES_H
