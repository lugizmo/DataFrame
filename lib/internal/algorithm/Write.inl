// Filename: Write.inl
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_WRITE_INL
#define LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_WRITE_INL

#include <span>
#include <type_traits>
#include <utility>

#include "lugizmo/dataframe/algorithm/ToVector.h"
#include "lugizmo/dataframe/internal/Assert.h"

namespace lgz::act {

    template<lgz::internal::DFExpressionRange Range, typename Target, typename Field>
    auto WriteField(Range&& range, Target& target, Field const& field) -> Target&
    {
        constexpr bool writable = requires(Target& destination, Field const& key, std::span<std::ranges::range_value_t<Range>> values) {
            destination.RecordSize();
            { destination.HasField(key) } -> std::convertible_to<bool>;
            { destination.AssignFieldValues(key, values) } -> std::same_as<bool>;
        };

        static_assert(writable, "lgz::act::WriteField requires a mutable target accepting the expression values and key.");

        if constexpr(writable)
        {
            auto values = ToVector(std::forward<Range>(range));
            LUGIZMO_ASSERT(values.size() == target.RecordSize(), "act::WriteField requires expression size to match target RecordSize().");

            if(!target.HasField(field))
            {
                if constexpr(requires { target.AddField(field); })
                {
                    [[maybe_unused]] auto const added = target.AddField(field);
                    LUGIZMO_ASSERT_TRACE(added, "act::WriteField expected AddField to add a missing target field.");
                }
                else
                {
                    LUGIZMO_ASSERT(false, "act::WriteField can add missing fields only when the target dataframe supports AddField().");
                    return target;
                }
            }

            [[maybe_unused]] auto const assigned = target.AssignFieldValues(field, std::span(values));
            LUGIZMO_ASSERT_TRACE(assigned, "act::WriteField expected AssignFieldValues to succeed after validating the target.");
        }
        return target;
    }

    template<lgz::internal::DFExpressionRange Range, typename Target, typename Record>
    auto WriteRecord(Range&& range, Target& target, Record const& record) -> Target&
    {
        constexpr bool writable = requires(Target& destination, Record const& key, std::span<std::ranges::range_value_t<Range>> values) {
            destination.FieldSize();
            { destination.HasRecord(key) } -> std::convertible_to<bool>;
            { destination.AssignRecordValues(key, values) } -> std::same_as<bool>;
        };

        static_assert(writable, "lgz::act::WriteRecord requires a mutable target accepting the expression values and key.");

        if constexpr(writable)
        {
            auto values = ToVector(std::forward<Range>(range));
            LUGIZMO_ASSERT(values.size() == target.FieldSize(), "act::WriteRecord requires expression size to match target FieldSize().");

            if(!target.HasRecord(record))
            {
                if constexpr(requires { target.AddRecord(record); })
                {
                    [[maybe_unused]] auto const added = target.AddRecord(record);
                    LUGIZMO_ASSERT_TRACE(added, "act::WriteRecord expected AddRecord to add a missing target record.");
                }
                else
                {
                    LUGIZMO_ASSERT(false, "act::WriteRecord can add missing records only when the target dataframe supports AddRecord().");
                    return target;
                }
            }

            [[maybe_unused]] auto const assigned = target.AssignRecordValues(record, std::span(values));
            LUGIZMO_ASSERT_TRACE(assigned, "act::WriteRecord expected AssignRecordValues to succeed after validating the target.");
        }
        return target;
    }

    namespace internal {

        /** @brief Stores a target dataframe and field key for pipeline writes. */
        template<typename Target, typename Field>
        class WriteFieldClosure
        {
        public:
            explicit constexpr WriteFieldClosure(Target& target, Field field) : target(&target), field(std::move(field)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend auto operator|(Input&& input, WriteFieldClosure const& closure) -> Target&
            {
                return WriteField(std::forward<Input>(input), *closure.target, closure.field);
            }

        private:
            Target* target;
            Field field;
        };

        /** @brief Stores a target dataframe and record key for pipeline writes. */
        template<typename Target, typename Record>
        class WriteRecordClosure
        {
        public:
            explicit constexpr WriteRecordClosure(Target& target, Record record) : target(&target), record(std::move(record)) {}

            template<lgz::internal::DFExpressionRange Input>
            friend auto operator|(Input&& input, WriteRecordClosure const& closure) -> Target&
            {
                return WriteRecord(std::forward<Input>(input), *closure.target, closure.record);
            }

        private:
            Target* target;
            Record record;
        };

    } // namespace internal

    template<typename Target, typename Field>
    [[nodiscard]] constexpr auto WriteField(Target& target, Field&& field)
    {
        return internal::WriteFieldClosure<Target, std::decay_t<Field>>(target, std::forward<Field>(field));
    }

    template<typename Target, typename Record>
    [[nodiscard]] constexpr auto WriteRecord(Target& target, Record&& record)
    {
        return internal::WriteRecordClosure<Target, std::decay_t<Record>>(target, std::forward<Record>(record));
    }

} // namespace lgz::act

#endif // LUGIZMO_DATAFRAME_INTERNAL_ALGORITHM_WRITE_INL
