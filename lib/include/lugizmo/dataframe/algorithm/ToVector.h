// Filename: ToVector.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_TO_VECTOR_H
#define LUGIZMO_DATAFRAME_ALGORITHM_TO_VECTOR_H

#include <memory_resource>
#include <ranges>
#include <utility>
#include <vector>

#include "lugizmo/dataframe/algorithm/AlgorithmTraits.h"

namespace lgz::act {

    /**
     * @brief Copies a one-dimensional dataframe expression into a PMR vector.
     * @details This is the current value-expression allocation boundary. Structural
     *          DataFrame materialization will be added once expressions carry field,
     *          record, shape, and key metadata.
     */
    template<typename Range>
    requires internal::DFExpressionRange<Range>
    [[nodiscard]] auto ToVector(Range&& range, std::pmr::memory_resource* const memoryResource)
            -> std::pmr::vector<std::ranges::range_value_t<Range>>
    {
        auto result = std::pmr::vector<std::ranges::range_value_t<Range>>(memoryResource);
        if constexpr (std::ranges::sized_range<Range>) result.reserve(std::ranges::size(range));
        for(auto&& value : range) result.emplace_back(std::forward<decltype(value)>(value));
        return result;
    }

    /**
     * @brief Copies a one-dimensional dataframe expression using an explicit PMR resource.
     */
    template<typename Range>
    requires internal::DFExpressionRange<Range>
    [[nodiscard]] auto ToVector(Range&& range, std::pmr::memory_resource& memoryResource)
            -> std::pmr::vector<std::ranges::range_value_t<Range>>
    {
        return ToVector(std::forward<Range>(range), &memoryResource);
    }

    /**
     * @brief Copies a one-dimensional dataframe expression using its carried memory resource.
     */
    template<typename Range>
    requires internal::DFExpressionRange<Range>
    [[nodiscard]] auto ToVector(Range&& range) -> std::pmr::vector<std::ranges::range_value_t<Range>>
    {
        auto* const memoryResource = range.MemoryResource();
        return ToVector(std::forward<Range>(range), memoryResource);
    }

    namespace internal {

        class ToVectorClosure
        {
        public:
            explicit constexpr ToVectorClosure(std::pmr::memory_resource* const memoryResource = nullptr) : memoryResource(memoryResource) {}

            template<typename Input>
            requires requires(Input&& input) { ToVector(std::forward<Input>(input)); }
            friend auto operator|(Input&& input, ToVectorClosure const& closure)
            {
                if(closure.memoryResource != nullptr) return ToVector(std::forward<Input>(input), closure.memoryResource);
                return ToVector(std::forward<Input>(input));
            }

        private:
            std::pmr::memory_resource* memoryResource;
        };

    } // namespace internal

    /**
     * @brief Creates a terminal pipeline action using the expression's memory resource.
     */
    [[nodiscard]] constexpr auto ToVector()
    {
        return internal::ToVectorClosure{};
    }

    /**
     * @brief Creates a terminal pipeline action using an explicit memory resource.
     */
    [[nodiscard]] constexpr auto ToVector(std::pmr::memory_resource* const memoryResource)
    {
        return internal::ToVectorClosure{memoryResource};
    }

    /**
     * @brief Creates a terminal pipeline action using an explicit memory resource.
     */
    [[nodiscard]] constexpr auto ToVector(std::pmr::memory_resource& memoryResource)
    {
        return internal::ToVectorClosure{&memoryResource};
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_ALGORITHM_TO_VECTOR_H
