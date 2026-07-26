// Filename: WriteTest.cpp
// Copyright 2026 Lukas Guz
// Licensed under the Apache License, Version 2.0.
// See the LICENSE file in the project root or at
// http://www.apache.org/licenses/LICENSE-2.0 for full license information.

//
// Test eager dataframe write actions.
//
// ✅ WriteField  - WriteField(expression, dataframe, key) / expression | WriteField(dataframe, key)
// ✅ WriteRecord - WriteRecord(expression, dataframe, key) / expression | WriteRecord(dataframe, key)
//

#include "gtest/gtest.h"

#include <utility>
#include <vector>

#include "lugizmo/dataframe/DataFrame.h"

using namespace lgz;

namespace {

    template<typename Range>
    concept CanWriteField = requires(Range range, DataFrame<int, int, int>& dataframe) { act::WriteField(range, dataframe, 0); };

    static_assert(!CanWriteField<std::vector<int>>);
    static_assert(!CanWriteField<decltype(std::declval<DataFrame<int, int, int>&>().ViewField(0))>);
    static_assert(CanWriteField<decltype(std::declval<DataFrame<int, int, int>&>() | view::Field(0))>);

} // namespace

/**
 * @brief WriteField overwrites an existing dataframe field.
 * @see   lgz::act::WriteField
 */
TEST(AlgoAct, WriteFieldExisting)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1}, {0, 1, 2}, {{1, 2}, {3, 4}, {5, 6}});

    auto& returned = act::WriteField(dataframe | view::Field(0) | view::Transform([](int const value) { return value * 10; }),
                                     dataframe,
                                     1);

    EXPECT_EQ(&returned, &dataframe);
    EXPECT_EQ((dataframe[1, 0]), 10);
    EXPECT_EQ((dataframe[1, 1]), 30);
    EXPECT_EQ((dataframe[1, 2]), 50);
}

/**
 * @brief WriteField adds a missing dataframe field before assignment.
 * @see   lgz::act::WriteField
 */
TEST(AlgoAct, WriteFieldMissing)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1}, {0, 1, 2}, {{1, 2}, {3, 4}, {5, 6}});

    auto& returned = dataframe | view::Field(0) |
                     view::Transform([](int const value) { return value + 100; }) |
                     act::WriteField(dataframe, 2);

    EXPECT_EQ(&returned, &dataframe);
    EXPECT_TRUE(dataframe.HasField(2));
    EXPECT_EQ((dataframe[2, 0]), 101);
    EXPECT_EQ((dataframe[2, 1]), 103);
    EXPECT_EQ((dataframe[2, 2]), 105);
}

/**
 * @brief WriteRecord overwrites an existing dataframe record.
 * @see   lgz::act::WriteRecord
 */
TEST(AlgoAct, WriteRecordExisting)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1, 2}, {0, 1}, {{1, 2, 3}, {4, 5, 6}});

    auto& returned = act::WriteRecord(dataframe | view::Record(0) | view::Transform([](int const value) { return value * 10; }),
                                      dataframe,
                                      1);

    EXPECT_EQ(&returned, &dataframe);
    EXPECT_EQ((dataframe[0, 1]), 10);
    EXPECT_EQ((dataframe[1, 1]), 20);
    EXPECT_EQ((dataframe[2, 1]), 30);
}

/**
 * @brief WriteRecord adds a missing dataframe record before assignment.
 * @see   lgz::act::WriteRecord
 */
TEST(AlgoAct, WriteRecordMissing)
{
    auto dataframe = DataFrame<int, int, int>::FromFieldsAndRecords({0, 1, 2}, {0, 1}, {{1, 2, 3}, {4, 5, 6}});

    auto& returned = dataframe | view::Record(0) |
                     view::Transform([](int const value) { return value + 100; }) |
                     act::WriteRecord(dataframe, 2);

    EXPECT_EQ(&returned, &dataframe);
    EXPECT_TRUE(dataframe.HasRecord(2));
    EXPECT_EQ((dataframe[0, 2]), 101);
    EXPECT_EQ((dataframe[1, 2]), 102);
    EXPECT_EQ((dataframe[2, 2]), 103);
}
