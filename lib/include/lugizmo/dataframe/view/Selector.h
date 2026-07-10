// Filename: Selector.h
// Copyright 2024 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DF_SELECTOR_H
#define LUGIZMO_DF_SELECTOR_H

#include <functional>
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

    } // namespace view

} // namespace lgz

#endif // LUGIZMO_DF_SELECTOR_H
