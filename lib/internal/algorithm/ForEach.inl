// Filename: ForEach.inl
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FOR_EACH_INL
#define LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FOR_EACH_INL

#include <algorithm>
#include <functional>
#include <ranges>
#include <utility>

namespace lgz::act {

    template<lgz::internal::DFExpressionRange Range, typename Function, typename Projection>
    constexpr auto ForEach(Range&& range, Function function, Projection projection)
    {
        constexpr bool invocable = requires { requires std::indirectly_unary_invocable<Function, std::projected<std::ranges::iterator_t<Range>, Projection>>; };
        static_assert(invocable, "lgz::act::ForEach requires a function invocable with the projected dataframe expression element.");

        if constexpr(invocable)
        {
            return std::ranges::for_each(std::forward<Range>(range), std::move(function), std::move(projection));
        }
    }

    namespace internal {

        template<typename Function, typename Projection>
        class ForEachClosure
        {
            Function   function;
            Projection projection;

        public:

            constexpr ForEachClosure(Function function, Projection projection) : function(std::move(function)), projection(std::move(projection)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend constexpr auto operator|(Input&& input, ForEachClosure const& closure)
            {
                constexpr bool viewable = std::ranges::viewable_range<Input>;
                static_assert(viewable, "lgz::act::ForEach pipeline requires a viewable dataframe expression.");
                if constexpr(viewable)
                {
                    auto const meta   = input.Meta();
                    auto       result = std::views::all(std::forward<Input>(input));
                    ForEach(result, closure.function, closure.projection);
                    return DFExpression(std::move(result), meta);
                }
            }
        };

    } // namespace internal

    template<typename Function, typename Projection>
    requires (!std::ranges::range<std::remove_cvref_t<Function>>)
    constexpr auto ForEach(Function function, Projection projection)
    {
        return internal::ForEachClosure<Function, Projection>(std::move(function), std::move(projection));
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_FOR_EACH_INL
