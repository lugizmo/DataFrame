// Filename: Predicates.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_PREDICATES_H
#define LUGIZMO_DATAFRAME_ALGORITHM_PREDICATES_H

#include <algorithm>
#include <functional>
#include <ranges>
#include <type_traits>
#include <utility>

#include "lugizmo/dataframe/algorithm/AlgorithmTraits.h"

namespace lgz::act {

    /**
     * @brief Returns whether every projected element satisfies `predicate`.
     */
    template<typename Range, typename Predicate, typename Projection = std::identity>
    requires internal::DFExpressionRange<Range>
    [[nodiscard]] constexpr auto AllOf(Range&& range, Predicate predicate, Projection projection = {}) -> bool
    {
        using Expression = std::remove_cvref_t<Range>;
        static_assert(Expression::template CanPredicate<Predicate, Projection>,
                      "lgz::act::AllOf requires a predicate invocable with the projected dataframe expression element.");

        return std::ranges::all_of(std::forward<Range>(range), std::move(predicate), std::move(projection));
    }

    /**
     * @brief Returns whether any projected element satisfies `predicate`.
     */
    template<typename Range, typename Predicate, typename Projection = std::identity>
    requires internal::DFExpressionRange<Range>
    [[nodiscard]] constexpr auto AnyOf(Range&& range, Predicate predicate, Projection projection = {}) -> bool
    {
        using Expression = std::remove_cvref_t<Range>;
        static_assert(Expression::template CanPredicate<Predicate, Projection>,
                      "lgz::act::AnyOf requires a predicate invocable with the projected dataframe expression element.");

        return std::ranges::any_of(std::forward<Range>(range), std::move(predicate), std::move(projection));
    }

    /**
     * @brief Returns whether no projected element satisfies `predicate`.
     */
    template<typename Range, typename Predicate, typename Projection = std::identity>
    requires internal::DFExpressionRange<Range>
    [[nodiscard]] constexpr auto NoneOf(Range&& range, Predicate predicate, Projection projection = {}) -> bool
    {
        using Expression = std::remove_cvref_t<Range>;
        static_assert(Expression::template CanPredicate<Predicate, Projection>,
                      "lgz::act::NoneOf requires a predicate invocable with the projected dataframe expression element.");

        return std::ranges::none_of(std::forward<Range>(range), std::move(predicate), std::move(projection));
    }

    /**
     * @brief Returns whether the projected range is sorted according to `compare`.
     */
    template<typename Range, typename Compare = std::ranges::less, typename Projection = std::identity>
    requires internal::DFExpressionRange<Range>
    [[nodiscard]] constexpr auto IsSorted(Range&& range, Compare compare = {}, Projection projection = {}) -> bool
    {
        using Expression = std::remove_cvref_t<Range>;
        static_assert(Expression::IsForward, "lgz::act::IsSorted requires a forward dataframe expression.");
        static_assert(Expression::template CanOrder<Compare, Projection>,
                      "lgz::act::IsSorted requires an ordering compatible with the projected dataframe expression element.");

        return std::ranges::is_sorted(std::forward<Range>(range), std::move(compare), std::move(projection));
    }

    namespace internal {

        template<typename Predicate, typename Projection>
        class AllOfClosure
        {
        public:
            explicit constexpr AllOfClosure(Predicate predicate, Projection projection) :
                predicate(std::move(predicate)), projection(std::move(projection))
            {}

            template<typename Input>
            requires requires(Input&& input, Predicate const& predicate, Projection const& projection) {
                AllOf(std::forward<Input>(input), predicate, projection);
            }
            friend constexpr auto operator|(Input&& input, AllOfClosure const& closure) -> bool
            {
                return AllOf(std::forward<Input>(input), closure.predicate, closure.projection);
            }

        private:
            Predicate predicate;
            Projection projection;
        };

        template<typename Predicate, typename Projection>
        class AnyOfClosure
        {
        public:
            explicit constexpr AnyOfClosure(Predicate predicate, Projection projection) :
                predicate(std::move(predicate)), projection(std::move(projection))
            {}

            template<typename Input>
            requires requires(Input&& input, Predicate const& predicate, Projection const& projection) {
                AnyOf(std::forward<Input>(input), predicate, projection);
            }
            friend constexpr auto operator|(Input&& input, AnyOfClosure const& closure) -> bool
            {
                return AnyOf(std::forward<Input>(input), closure.predicate, closure.projection);
            }

        private:
            Predicate predicate;
            Projection projection;
        };

        template<typename Predicate, typename Projection>
        class NoneOfClosure
        {
        public:
            explicit constexpr NoneOfClosure(Predicate predicate, Projection projection) :
                predicate(std::move(predicate)), projection(std::move(projection))
            {}

            template<typename Input>
            requires requires(Input&& input, Predicate const& predicate, Projection const& projection) {
                NoneOf(std::forward<Input>(input), predicate, projection);
            }
            friend constexpr auto operator|(Input&& input, NoneOfClosure const& closure) -> bool
            {
                return NoneOf(std::forward<Input>(input), closure.predicate, closure.projection);
            }

        private:
            Predicate predicate;
            Projection projection;
        };

        class IsSortedClosure
        {
        public:
            template<typename Input>
            requires requires(Input&& input) { IsSorted(std::forward<Input>(input)); }
            friend constexpr auto operator|(Input&& input, IsSortedClosure) -> bool
            {
                return IsSorted(std::forward<Input>(input));
            }
        };

    } // namespace internal

    /**
     * @brief Binds a predicate for terminal pipeline use: `range | AllOf(predicate)`.
     */
    template<typename Predicate, typename Projection = std::identity>
    requires internal::NotDataFrame<Predicate> && (!std::ranges::range<std::remove_cvref_t<Predicate>>)
    [[nodiscard]] constexpr auto AllOf(Predicate predicate, Projection projection = {})
    {
        return internal::AllOfClosure<std::decay_t<Predicate>, std::decay_t<Projection>>(
                std::move(predicate), std::move(projection));
    }

    /**
     * @brief Binds a predicate for terminal pipeline use: `range | AnyOf(predicate)`.
     */
    template<typename Predicate, typename Projection = std::identity>
    requires internal::NotDataFrame<Predicate> && (!std::ranges::range<std::remove_cvref_t<Predicate>>)
    [[nodiscard]] constexpr auto AnyOf(Predicate predicate, Projection projection = {})
    {
        return internal::AnyOfClosure<std::decay_t<Predicate>, std::decay_t<Projection>>(
                std::move(predicate), std::move(projection));
    }

    /**
     * @brief Binds a predicate for terminal pipeline use: `range | NoneOf(predicate)`.
     */
    template<typename Predicate, typename Projection = std::identity>
    requires internal::NotDataFrame<Predicate> && (!std::ranges::range<std::remove_cvref_t<Predicate>>)
    [[nodiscard]] constexpr auto NoneOf(Predicate predicate, Projection projection = {})
    {
        return internal::NoneOfClosure<std::decay_t<Predicate>, std::decay_t<Projection>>(
                std::move(predicate), std::move(projection));
    }

    /**
     * @brief Creates a terminal pipeline action: `range | IsSorted()`.
     */
    [[nodiscard]] constexpr auto IsSorted()
    {
        return internal::IsSortedClosure{};
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_ALGORITHM_PREDICATES_H
