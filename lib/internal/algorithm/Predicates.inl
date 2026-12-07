// Filename: Predicates.inl
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_PREDICATES_INL
#define LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_PREDICATES_INL

#include <algorithm>
#include <functional>
#include <ranges>
#include <type_traits>
#include <utility>

namespace lgz::act {

    template<lgz::internal::DFExpressionRange Range, typename Predicate, typename Projection>
    [[nodiscard]] constexpr auto AllOf(Range&& range, Predicate predicate, Projection projection) -> bool
    {
        constexpr bool compatible = requires { requires std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<Range>, Projection>>; };
        static_assert(compatible, "lgz::act::AllOf requires a predicate invocable with the projected dataframe expression element.");

        if constexpr(compatible) return std::ranges::all_of(std::forward<Range>(range), std::move(predicate), std::move(projection));
    }

    template<lgz::internal::DFExpressionRange Range, typename Predicate, typename Projection>
    [[nodiscard]] constexpr auto AnyOf(Range&& range, Predicate predicate, Projection projection) -> bool
    {
        constexpr bool compatible = requires { requires std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<Range>, Projection>>; };
        static_assert(compatible, "lgz::act::AnyOf requires a predicate invocable with the projected dataframe expression element.");

        if constexpr(compatible) return std::ranges::any_of(std::forward<Range>(range), std::move(predicate), std::move(projection));
    }

    template<lgz::internal::DFExpressionRange Range, typename Predicate, typename Projection>
    [[nodiscard]] constexpr auto NoneOf(Range&& range, Predicate predicate, Projection projection) -> bool
    {
        constexpr bool compatible = requires { requires std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<Range>, Projection>>; };
        static_assert(compatible, "lgz::act::NoneOf requires a predicate invocable with the projected dataframe expression element.");

        if constexpr(compatible) return std::ranges::none_of(std::forward<Range>(range), std::move(predicate), std::move(projection));
    }

    template<lgz::internal::DFExpressionRange Range, typename Compare, typename Projection>
    [[nodiscard]] constexpr auto IsSorted(Range&& range, Compare compare, Projection projection) -> bool
    {
        constexpr bool forward = std::ranges::forward_range<Range>;
        constexpr bool ordered = requires {
            requires std::indirect_strict_weak_order<Compare, std::projected<std::ranges::iterator_t<Range>, Projection>,
                                                     std::projected<std::ranges::iterator_t<Range>, Projection>>;
        };
        static_assert(forward, "lgz::act::IsSorted requires a forward dataframe expression.");
        static_assert(ordered, "lgz::act::IsSorted requires an ordering compatible with the projected dataframe expression element.");

        if constexpr(forward && ordered) return std::ranges::is_sorted(std::forward<Range>(range), std::move(compare), std::move(projection));
    }

    namespace internal {

        /** @brief Stores an `AllOf` predicate and projection for terminal pipeline use. */
        template<typename Predicate, typename Projection>
        class AllOfClosure
        {
        public:
            explicit constexpr AllOfClosure(Predicate predicate, Projection projection) : predicate(std::move(predicate)), projection(std::move(projection)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, AllOfClosure const& closure) -> bool
            {
                return AllOf(std::forward<Input>(input), closure.predicate, closure.projection);
            }

        private:
            Predicate predicate;
            Projection projection;
        };

        /** @brief Stores an `AnyOf` predicate and projection for terminal pipeline use. */
        template<typename Predicate, typename Projection>
        class AnyOfClosure
        {
        public:
            explicit constexpr AnyOfClosure(Predicate predicate, Projection projection) : predicate(std::move(predicate)), projection(std::move(projection)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, AnyOfClosure const& closure) -> bool
            {
                return AnyOf(std::forward<Input>(input), closure.predicate, closure.projection);
            }

        private:
            Predicate predicate;
            Projection projection;
        };

        /** @brief Stores a `NoneOf` predicate and projection for terminal pipeline use. */
        template<typename Predicate, typename Projection>
        class NoneOfClosure
        {
        public:
            explicit constexpr NoneOfClosure(Predicate predicate, Projection projection) : predicate(std::move(predicate)), projection(std::move(projection)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, NoneOfClosure const& closure) -> bool
            {
                return NoneOf(std::forward<Input>(input), closure.predicate, closure.projection);
            }

        private:
            Predicate predicate;
            Projection projection;
        };

        /** @brief Terminal pipeline closure that evaluates `act::IsSorted`. */
        template<typename Compare, typename Projection>
        class IsSortedClosure
        {
            Compare compare;
            Projection projection;

        public:
            constexpr IsSortedClosure(Compare compare, Projection projection) : compare(std::move(compare)), projection(std::move(projection)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, IsSortedClosure const& closure) -> bool
            {
                return IsSorted(std::forward<Input>(input), closure.compare, closure.projection);
            }
        };

    } // namespace internal

    template<lgz::internal::NotDataFrame Predicate, typename Projection>
    requires (!std::ranges::range<std::remove_cvref_t<Predicate>>)
    [[nodiscard]] constexpr auto AllOf(Predicate predicate, Projection projection)
    {
        return internal::AllOfClosure<std::decay_t<Predicate>, std::decay_t<Projection>>(std::move(predicate), std::move(projection));
    }

    template<lgz::internal::NotDataFrame Predicate, typename Projection>
    requires (!std::ranges::range<std::remove_cvref_t<Predicate>>)
    [[nodiscard]] constexpr auto AnyOf(Predicate predicate, Projection projection)
    {
        return internal::AnyOfClosure<std::decay_t<Predicate>, std::decay_t<Projection>>(std::move(predicate), std::move(projection));
    }

    template<lgz::internal::NotDataFrame Predicate, typename Projection>
    requires (!std::ranges::range<std::remove_cvref_t<Predicate>>)
    [[nodiscard]] constexpr auto NoneOf(Predicate predicate, Projection projection)
    {
        return internal::NoneOfClosure<std::decay_t<Predicate>, std::decay_t<Projection>>(std::move(predicate), std::move(projection));
    }

    template<typename Compare, typename Projection>
    requires (!std::ranges::range<std::remove_cvref_t<Compare>>)
    [[nodiscard]] constexpr auto IsSorted(Compare compare, Projection projection)
    {
        return internal::IsSortedClosure<Compare, Projection>(std::move(compare), std::move(projection));
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_PREDICATES_INL
