// Filename: Transform.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_TRANSFORM_H
#define LUGIZMO_DATAFRAME_ALGORITHM_TRANSFORM_H

#include <concepts>
#include <functional>
#include <ranges>
#include <type_traits>
#include <utility>

#include "lugizmo/dataframe/algorithm/AlgorithmTraits.h"
#include "lugizmo/dataframe/algorithm/Expression.h"

namespace lgz::view {

    namespace internal {

        template<typename Function, typename Projection, typename Reference>
        concept TransformInvocable = requires(Function& function, Projection& projection, Reference&& reference) {
            std::invoke(function, std::invoke(projection, std::forward<Reference>(reference)));
        };

    } // namespace internal

    /**
     * @brief Creates a lazy transformed expression.
     * @details The source expression is neither modified nor evaluated when the
     *          adaptor is created. Each dereference applies `projection` to the
     *          selected element and then invokes `function` with the projected value.
     */
    template<typename Range, typename Function, typename Projection = std::identity>
    requires act::internal::DFExpressionRange<Range>
    constexpr auto Transform(Range&& range, Function function, Projection projection = {})
    {
        using StoredFunction   = std::decay_t<Function>;
        using StoredProjection = std::decay_t<Projection>;
        using Reference        = std::ranges::range_reference_t<Range>;

        static_assert(std::copy_constructible<StoredFunction>, "lgz::view::Transform requires a copy-constructible function.");
        static_assert(std::copy_constructible<StoredProjection>, "lgz::view::Transform requires a copy-constructible projection.");
        static_assert(internal::TransformInvocable<StoredFunction, StoredProjection, Reference>,
                      "lgz::view::Transform requires a function invocable with the projected dataframe expression element.");

        auto const meta = range.Meta();
        auto transformed = std::views::all(std::forward<Range>(range)) |
                           std::views::transform(
                                   [function   = StoredFunction(std::move(function)),
                                    projection = StoredProjection(std::move(projection))](auto&& element) mutable -> decltype(auto) {
                                       return std::invoke(function, std::invoke(projection, std::forward<decltype(element)>(element)));
                                   });
        return DFExpression(std::move(transformed), meta);
    }

    namespace internal {

        template<typename Function, typename Projection>
        class TransformClosure
        {
        public:
            explicit constexpr TransformClosure(Function function, Projection projection) :
                function(std::move(function)), projection(std::move(projection))
            {}

            template<typename Input>
            requires requires(Input&& input, Function const& function, Projection const& projection) {
                Transform(std::forward<Input>(input), function, projection);
            }
            friend constexpr auto operator|(Input&& input, TransformClosure const& closure)
            {
                return Transform(std::forward<Input>(input), closure.function, closure.projection);
            }

        private:
            Function function;
            Projection projection;
        };

    } // namespace internal

    /**
     * @brief Binds a transform function for pipeline use: `range | Transform(function)`.
     */
    template<typename Function>
    constexpr auto Transform(Function function)
    {
        return internal::TransformClosure<std::decay_t<Function>, std::identity>(std::move(function), {});
    }

} // namespace lgz::view

#endif // LUGIZMO_DATAFRAME_ALGORITHM_TRANSFORM_H
