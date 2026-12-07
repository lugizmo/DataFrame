// Filename: Transform.inl
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_TRANSFORM_INL
#define LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_TRANSFORM_INL

#include <concepts>
#include <functional>
#include <ranges>
#include <type_traits>
#include <utility>

#include "lugizmo/dataframe/algorithm/Expression.h"

namespace lgz::view {

    template<lgz::internal::DFExpressionRange Range, typename Function, typename Projection>
    constexpr auto Transform(Range&& range, Function function, Projection projection)
    {
        using StoredFunction   = std::decay_t<Function>;
        using StoredProjection = std::decay_t<Projection>;
        using Reference        = std::ranges::range_reference_t<Range>;

        constexpr bool viewable = std::ranges::viewable_range<Range>;
        constexpr bool invocable =
                requires(Function& fn, Projection& project, Reference&& reference) { std::invoke(fn, std::invoke(project, std::forward<Reference>(reference))); };

        static_assert(viewable, "lgz::view::Transform requires a viewable dataframe expression.");
        static_assert(std::copy_constructible<StoredFunction>, "lgz::view::Transform requires a copy-constructible function.");
        static_assert(std::copy_constructible<StoredProjection>, "lgz::view::Transform requires a copy-constructible projection.");
        static_assert(invocable, "lgz::view::Transform requires a function invocable with the projected dataframe expression element.");

        if constexpr(viewable && invocable && std::copy_constructible<StoredFunction> && std::copy_constructible<StoredProjection>)
        {
            using Result = decltype(std::invoke(std::declval<Function&>(), std::invoke(std::declval<Projection&>(), std::declval<Reference>())));
            static_assert(!std::is_void_v<Result>, "lgz::view::Transform requires a non-void result.");

            if constexpr(!std::is_void_v<Result>)
            {
                auto const meta        = range.Meta();
                auto       transformed = std::views::all(std::forward<Range>(range)) |
                                         std::views::transform([function   = StoredFunction(std::move(function)),
                                                                projection = StoredProjection(std::move(projection))](auto&& element) mutable -> decltype(auto) {
                                       return std::invoke(function, std::invoke(projection, std::forward<decltype(element)>(element)));
                                         });
                return DFExpression(std::move(transformed), meta);
            }
        }
    }

    namespace internal {

        /** @brief Stores a transform function and projection for lazy pipeline use. */
        template<typename Function, typename Projection>
        class TransformClosure
        {
        public:
            explicit constexpr TransformClosure(Function function, Projection projection) :
                function(std::move(function)), projection(std::move(projection))
            {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, TransformClosure const& closure)
            {
                return Transform(std::forward<Input>(input), closure.function, closure.projection);
            }

        private:
            Function function;
            Projection projection;
        };

    } // namespace internal

    template<typename Function, typename Projection>
    requires (!std::ranges::range<std::remove_cvref_t<Function>>)
    constexpr auto Transform(Function function, Projection projection)
    {
        return internal::TransformClosure<std::decay_t<Function>, std::decay_t<Projection>>(std::move(function), std::move(projection));
    }

} // namespace lgz::view

#endif // LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_TRANSFORM_INL
