// Filename: ToVector.inl
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_TO_VECTOR_INL
#define LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_TO_VECTOR_INL

#include <memory_resource>
#include <ranges>
#include <utility>
#include <vector>

namespace lgz::act {

    template<lgz::internal::DFExpressionRange Range>
    [[nodiscard]] auto ToVector(Range&& range, std::pmr::memory_resource* const memoryResource) -> std::pmr::vector<std::ranges::range_value_t<Range>>
    {
        using Value = std::ranges::range_value_t<Range>;

        constexpr bool movable       = std::move_constructible<Value>;
        constexpr bool constructible = std::constructible_from<Value, std::ranges::range_reference_t<Range>>;

        static_assert(movable, "lgz::act::ToVector requires a move-constructible value type.");
        static_assert(constructible, "lgz::act::ToVector requires the value type to be constructible from the expression reference.");

        if constexpr(movable && constructible)
        {
            auto* const resource = memoryResource != nullptr ? memoryResource : range.MemoryResource();
            auto        result   = std::pmr::vector<Value>(resource);

            if constexpr(std::ranges::sized_range<Range>) result.reserve(std::ranges::size(range));

            for(auto&& value : range) result.emplace_back(std::forward<decltype(value)>(value));
            return result;
        }
    }

    template<lgz::internal::DFExpressionRange Range>
    [[nodiscard]] auto ToVector(Range&& range, std::pmr::memory_resource& memoryResource)
            -> std::pmr::vector<std::ranges::range_value_t<Range>>
    {
        return ToVector(std::forward<Range>(range), &memoryResource);
    }

    template<lgz::internal::DFExpressionRange Range>
    [[nodiscard]] auto ToVector(Range&& range) -> std::pmr::vector<std::ranges::range_value_t<Range>>
    {
        auto* const memoryResource = range.MemoryResource();
        return ToVector(std::forward<Range>(range), memoryResource);
    }

    namespace internal {

        /** @brief Stores an optional memory resource for terminal `ToVector` pipeline use. */
        class ToVectorClosure
        {
        public:
            explicit constexpr ToVectorClosure(std::pmr::memory_resource* const memoryResource = nullptr) : memoryResource(memoryResource) {}

            template<lgz::internal::DFExpressionRange Input>
            friend auto operator|(Input&& input, ToVectorClosure const& closure)
            {
                if(closure.memoryResource != nullptr) return ToVector(std::forward<Input>(input), closure.memoryResource);
                return ToVector(std::forward<Input>(input));
            }

        private:
            std::pmr::memory_resource* memoryResource;
        };

    } // namespace internal

    [[nodiscard]] constexpr auto ToVector()
    {
        return internal::ToVectorClosure{};
    }

    [[nodiscard]] constexpr auto ToVector(std::pmr::memory_resource* const memoryResource)
    {
        return internal::ToVectorClosure{memoryResource};
    }

    [[nodiscard]] constexpr auto ToVector(std::pmr::memory_resource& memoryResource)
    {
        return internal::ToVectorClosure{&memoryResource};
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_TO_VECTOR_INL
