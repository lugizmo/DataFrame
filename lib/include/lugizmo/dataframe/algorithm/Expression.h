// Filename: Expression.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_EXPRESSION_H
#define LUGIZMO_DATAFRAME_ALGORITHM_EXPRESSION_H

#include <concepts>
#include <functional>
#include <memory_resource>
#include <ranges>
#include <utility>

namespace lgz::internal {

    /**
     * @brief Opt-in tag for Lugizmo dataframe expression ranges.
     */
    struct DFExpressionTag
    {
    };

} // namespace lgz::internal

namespace lgz {

    /**
     * @brief Metadata carried by a Lugizmo dataframe expression.
     * @details The memory resource pointer is non-owning. Any supplied resource
     *          must outlive expression operations that use it, such as future
     *          materialization actions.
     */
    struct DFExpressionMeta
    {
        std::pmr::memory_resource* memoryResource = nullptr;
    };

    /**
     * @brief Lightweight Lugizmo marker for a lazy composed dataframe value expression.
     * @details `DFExpression` preserves dataframe-library identity after `lgz::view`
     *          adaptors wrap an input range in standard range views. It is still a
     *          normal view and forwards iteration to the stored base view.
     *
     *          Metadata is intentionally small and non-owning. It gives later
     *          materialization and kernel/fusion work one place to attach expression
     *          properties without changing every adaptor signature.
     */
    template<typename View>
    class DFExpression : public std::ranges::view_interface<DFExpression<View>>
    {
        static_assert(std::ranges::view<View>, "DFExpression requires a standard view type.");

        View view;
        DFExpressionMeta meta;

    public:

        using ExpressionTag = internal::DFExpressionTag;
        using ViewType      = View;
        using Iterator      = std::ranges::iterator_t<View>;
        using ReferenceType = std::ranges::range_reference_t<View>;
        using ValueType     = std::ranges::range_value_t<View>;

        static constexpr bool IsMutable = std::ranges::output_range<View&, ValueType const&>;
        static constexpr bool IsForward = std::ranges::forward_range<View>;
        static constexpr bool IsSized   = std::ranges::sized_range<View>;

        template<typename Value>
        static constexpr bool CanAssign = std::ranges::output_range<View&, Value const&>;

        template<typename Predicate, typename Projection = std::identity>
        static constexpr bool CanPredicate = std::indirect_unary_predicate<Predicate, std::projected<Iterator, Projection>>;

        template<typename Compare, typename Projection = std::identity>
        static constexpr bool CanOrder = std::indirect_strict_weak_order<Compare, std::projected<Iterator, Projection>, std::projected<Iterator, Projection>>;

        // ======== CONSTRUCTION ===================================================================================================================================================

        constexpr DFExpression() requires std::default_initializable<View> = default;

        explicit constexpr DFExpression(View baseView, DFExpressionMeta expressionMeta = {}) : view(std::move(baseView)), meta(expressionMeta) {}

        // ======== ACCESS =========================================================================================================================================================

        [[nodiscard]] constexpr auto Base() noexcept -> View& { return view; }
        [[nodiscard]] constexpr auto Base() const noexcept -> View const& { return view; }

        [[nodiscard]] constexpr auto Meta() const noexcept -> DFExpressionMeta const& { return meta; }

        [[nodiscard]] auto MemoryResource() const noexcept -> std::pmr::memory_resource*
        {
            if(meta.memoryResource != nullptr) return meta.memoryResource;
            return std::pmr::get_default_resource();
        }

        // ======== ITERATORS ======================================================================================================================================================
        // NOLINTBEGIN(readability-identifier-naming)

        [[nodiscard]] constexpr auto begin() { return std::ranges::begin(view); }
        [[nodiscard]] constexpr auto end() { return std::ranges::end(view); }

        [[nodiscard]] constexpr auto begin() const requires std::ranges::range<View const>
        {
            return std::ranges::begin(view);
        }

        [[nodiscard]] constexpr auto end() const requires std::ranges::range<View const>
        {
            return std::ranges::end(view);
        }

        [[nodiscard]] constexpr auto size() requires std::ranges::sized_range<View>
        {
            return std::ranges::size(view);
        }

        [[nodiscard]] constexpr auto size() const requires std::ranges::sized_range<View const>
        {
            return std::ranges::size(view);
        }

        // NOLINTEND(readability-identifier-naming)
    };

    template<typename View>
    DFExpression(View) -> DFExpression<View>;

} // namespace lgz

#endif // LUGIZMO_DATAFRAME_ALGORITHM_EXPRESSION_H
