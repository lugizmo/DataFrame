// Filename: Write.h
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

#ifndef LUGIZMO_DATAFRAME_ALGORITHM_WRITE_H
#define LUGIZMO_DATAFRAME_ALGORITHM_WRITE_H

#include "AlgorithmTraits.h"

namespace lgz::act {

    /**
     * @brief Evaluates a one-dimensional expression and writes it into a dataframe field.
     * @details If the field does not exist and the dataframe supports single-field
     *          insertion, the field is added before assignment. The expression length
     *          must match the dataframe record count (asserted precondition).
     *          Staging completes before any target mutation, including when source
     *          and target alias. Staging uses the expression memory resource.
     * @return Target dataframe by reference; structural insertion invalidates views.
     *
     * @code{.cpp}
     * act::WriteField(df | view::Field(0), target, 1);
     * df | view::Field(0) | act::WriteField(target, 1);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Target, typename Field>
    auto WriteField(Range&& range, Target& target, Field const& field) -> Target&;

    /**
     * @brief Evaluates a one-dimensional expression and writes it into a dataframe record.
     * @details If the record does not exist and the dataframe supports single-record
     *          insertion, the record is added before assignment. The expression length
     *          must match the dataframe field count (asserted precondition).
     *          Staging completes before any target mutation, including when source
     *          and target alias. Staging uses the expression memory resource.
     * @return Target dataframe by reference; structural insertion invalidates views.
     *
     * @code{.cpp}
     * act::WriteRecord(df | view::Record(0), target, 1);
     * df | view::Record(0) | act::WriteRecord(target, 1);
     * @endcode
     */
    template<lgz::internal::DFExpressionRange Range, typename Target, typename Record>
    auto WriteRecord(Range&& range, Target& target, Record const& record) -> Target&;

    /**
     * @brief Creates a pipeline action that writes into a dataframe field.
     *
     * @code{.cpp}
     * df | view::Field(0) | act::WriteField(target, 1);
     * @endcode
     */
    template<typename Target, typename Field>
    [[nodiscard]] constexpr auto WriteField(Target& target, Field&& field);

    /**
     * @brief Creates a pipeline action that writes into a dataframe record.
     *
     * @code{.cpp}
     * df | view::Record(0) | act::WriteRecord(target, 1);
     * @endcode
     */
    template<typename Target, typename Record>
    [[nodiscard]] constexpr auto WriteRecord(Target& target, Record&& record);

} // namespace lgz::act

#include "internal/algorithm/Write.inl"

#endif // LUGIZMO_DATAFRAME_ALGORITHM_WRITE_H
