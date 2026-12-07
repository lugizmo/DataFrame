// Filename: Selector.h
// Copyright 2024 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DF_SELECTOR_H
#define LUGIZMO_DF_SELECTOR_H

#include <concepts>
#include <functional>
#include <initializer_list>
#include <memory_resource>
#include <vector>

#include "lugizmo/dataframe/algorithm/Expression.h"
#include <type_traits>
#include <utility>

namespace lgz {

    namespace internal {

        /**
         * @brief Stores a selection key according to its compile-time storage policy.
         * @tparam Key     Selection key type.
         * @tparam Storage Either `Key` or `std::reference_wrapper<Key const>`.
         */
        template<typename Key, typename Storage>
        class SelectionValue;

        /** @brief Borrowed selection storage used for lvalue keys. */
        template<typename Key>
        class SelectionValue<Key, std::reference_wrapper<Key const>>
        {
            using Reference = std::reference_wrapper<Key const>;
            Reference value;

        public:

            constexpr explicit SelectionValue(Key const& key) noexcept :
                value(std::cref(key))
            {
            }

            /** @return Reference to the borrowed key. */
            [[nodiscard]] constexpr auto Value() const noexcept -> Key const&
            {
                return value.get();
            }
        };

        /** @brief Owning selection storage used for rvalue keys. */
        template<typename Key>
        class SelectionValue<Key, Key>
        {
            Key value;

        public:
            constexpr explicit SelectionValue(Key&& key) noexcept(std::is_nothrow_move_constructible_v<Key>) :
                value(std::move(key))
            {
            }

            constexpr explicit SelectionValue(Key const&& key) noexcept(std::is_nothrow_copy_constructible_v<Key>)
                requires std::is_copy_constructible_v<Key> :
                value(key)
            {
            }

            /** @return Reference to the owned key. */
            [[nodiscard]] constexpr auto Value() const noexcept -> Key const&
            {
                return value;
            }
        };

        /**
         * @brief Stores a key selection; lvalues are borrowed and rvalues are owned.
         */
        template<typename Selection, bool SelectFields>
        class SliceSelection
        {
            Selection selection;

        public:
            explicit SliceSelection(Selection selected) : selection(std::forward<Selection>(selected)) {}

            template<typename Frame, typename Self>
                requires std::same_as<std::remove_cvref_t<Self>, SliceSelection> && ((SelectFields &&
                                                                                      requires(Frame& frame, Self&& adaptor) {
                                                                                          frame.SliceFields(adaptor.selection);
                                                                                          frame.MemoryResource();
                                                                                      }) ||
                                                                                     (!SelectFields &&
                                                                                      requires(Frame& frame, Self&& adaptor) {
                                                                                          frame.SliceRecords(adaptor.selection);
                                                                                          frame.MemoryResource();
                                                                                      }))
            friend auto operator|(Frame& frame, Self&& adaptor)
            {
                auto const meta = DFExpressionMeta{.memoryResource = frame.MemoryResource().get()};
                if constexpr(SelectFields) return DFExpression(frame.SliceFields(adaptor.selection), meta);
                else return DFExpression(frame.SliceRecords(adaptor.selection), meta);
            }
        };

    } // namespace internal

    namespace view {

    /**
     * @brief Lazy DataFrame adaptor selecting one field's values.
     *
     * An lvalue key is borrowed without copying. The adaptor owns an rvalue key.
     * A borrowing adaptor must not outlive its key.
     *
     * @tparam F       Field key type.
     * @tparam Storage Compile-time borrowed or owning storage policy.
     */
    template<typename F, typename Storage = F>
    struct Field : internal::SelectionValue<F, Storage>
    {
        using internal::SelectionValue<F, Storage>::SelectionValue;
    };

    template<typename F>
    Field(F&) -> Field<std::remove_cv_t<F>, std::reference_wrapper<std::remove_cv_t<F> const>>;

    template<typename F>
    Field(F&&) -> Field<std::remove_cvref_t<F>>;

    /**
     * @brief DataFrame pipeline adaptor selecting one field with record keys.
     *
     * Storage and lifetime semantics match `Field`.
     *
     * @see Field
     * @tparam F       Field key type.
     * @tparam Storage Compile-time borrowed or owning storage policy.
     */
    template<typename F, typename Storage = F>
    struct FieldIndexed : internal::SelectionValue<F, Storage>
    {
        using internal::SelectionValue<F, Storage>::SelectionValue;
    };

    template<typename F>
    FieldIndexed(F&) -> FieldIndexed<std::remove_cv_t<F>, std::reference_wrapper<std::remove_cv_t<F> const>>;

    template<typename F>
    FieldIndexed(F&&) -> FieldIndexed<std::remove_cvref_t<F>>;

    /**
     * @brief DataFrame pipeline adaptor selecting one record's values.
     *
     * Storage and lifetime semantics match `Field`.
     *
     * @see Field
     * @tparam R       Record key type.
     * @tparam Storage Compile-time borrowed or owning storage policy.
     */
    template<typename R, typename Storage = R>
    struct Record : internal::SelectionValue<R, Storage>
    {
        using internal::SelectionValue<R, Storage>::SelectionValue;
    };

    template<typename R>
    Record(R&) -> Record<std::remove_cv_t<R>, std::reference_wrapper<std::remove_cv_t<R> const>>;

    template<typename R>
    Record(R&&) -> Record<std::remove_cvref_t<R>>;

    /**
     * @brief DataFrame pipeline adaptor selecting one record with field keys.
     *
     * Storage and lifetime semantics match `Field`.
     *
     * @see Record
     * @tparam R       Record key type.
     * @tparam Storage Compile-time borrowed or owning storage policy.
     */
    template<typename R, typename Storage = R>
    struct RecordIndexed : internal::SelectionValue<R, Storage>
    {
        using internal::SelectionValue<R, Storage>::SelectionValue;
    };

    template<typename R>
    RecordIndexed(R&) -> RecordIndexed<std::remove_cv_t<R>, std::reference_wrapper<std::remove_cv_t<R> const>>;

    template<typename R>
    RecordIndexed(R&&) -> RecordIndexed<std::remove_cvref_t<R>>;

    /**
     * @brief Selects multiple fields across all records as a flattened expression.
     * @details Key ranges and range-index bounds follow SliceFields semantics:
     *          physical storage order, empty on missing keys, no duplicate keys.
     *          Lvalue selections are borrowed until application; rvalues are owned.
     *          The resulting slice owns its mapping but borrows dataframe storage.
     */
    template<typename Selection>
    [[nodiscard]] auto Fields(Selection&& selection)
    {
        return internal::SliceSelection<Selection, true>(std::forward<Selection>(selection));
    }

    /** @brief Owns brace-list keys using the default PMR resource at construction. */
    template<typename Key>
    [[nodiscard]] auto Fields(std::initializer_list<Key> keys)
    {
        return internal::SliceSelection<std::pmr::vector<Key>, true>(std::pmr::vector<Key>(keys));
    }

    /** @brief Selects multiple records across all fields; lifetime rules match Fields. */
    template<typename Selection>
    [[nodiscard]] auto Records(Selection&& selection)
    {
        return internal::SliceSelection<Selection, false>(std::forward<Selection>(selection));
    }

    /** @brief Owns brace-list keys using the default PMR resource at construction. */
    template<typename Key>
    [[nodiscard]] auto Records(std::initializer_list<Key> keys)
    {
        return internal::SliceSelection<std::pmr::vector<Key>, false>(std::pmr::vector<Key>(keys));
    }

    /** @brief Selects every cell in storage order, without allocating a mapping. */
    struct AllFields
    {
        template<typename Frame>
        requires requires(Frame& frame) { frame.Slice(); frame.MemoryResource(); }
        friend auto operator|(Frame& frame, AllFields)
        {
            return DFExpression(frame.Slice(), DFExpressionMeta{.memoryResource = frame.MemoryResource().get()});
        }
    };

    } // namespace view

} // namespace lgz

#endif // LUGIZMO_DF_SELECTOR_H
