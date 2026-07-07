# Filename: CMakeLists.txt
# Copyright 2024-2026 Lukas Guz
# Licensed under the Apache License, Version 2.0.
# See the LICENSE file in the project root or at
# http://www.apache.org/licenses/LICENSE-2.0 for full license information.

if(LUGIZMO_DF_BUILD_BENCHMARKS)

    add_executable(LuDataFrameBenchmarks
            concepts/ViewTypesBenchmark.cpp
            real/UCIHouseholdPowerBenchmark.cpp
            main.cpp
    )

    if(LUGIZMO_DF_BENCHMARK_UCI_HOUSEHOLD_POWER)
        if(LUGIZMO_DF_UCI_HOUSEHOLD_POWER_FILE)
            if(NOT EXISTS "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_FILE}")
                message(FATAL_ERROR
                        "LUGIZMO_DF_UCI_HOUSEHOLD_POWER_FILE does not exist: "
                        "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_FILE}")
            endif()
            set(LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DATASET
                "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_FILE}")
        else()
            set(LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DIR
                "${CMAKE_CURRENT_BINARY_DIR}/data/uci_household_power")
            set(LUGIZMO_DF_UCI_HOUSEHOLD_POWER_ARCHIVE
                "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DIR}/household_power_consumption.zip")
            set(LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DATASET
                "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DIR}/household_power_consumption.txt")

            file(MAKE_DIRECTORY "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DIR}")

            if(NOT EXISTS "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DATASET}")
                if(NOT EXISTS "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_ARCHIVE}")
                    message(STATUS "Lugizmo DF - Downloading UCI household-power dataset...")
                    file(DOWNLOAD
                            "https://archive.ics.uci.edu/static/public/235/individual%2Bhousehold%2Belectric%2Bpower%2Bconsumption.zip"
                            "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_ARCHIVE}"
                            STATUS LUGIZMO_DF_UCI_DOWNLOAD_STATUS
                            SHOW_PROGRESS
                            TLS_VERIFY ON)

                    list(GET LUGIZMO_DF_UCI_DOWNLOAD_STATUS 0 LUGIZMO_DF_UCI_DOWNLOAD_CODE)
                    list(GET LUGIZMO_DF_UCI_DOWNLOAD_STATUS 1 LUGIZMO_DF_UCI_DOWNLOAD_MESSAGE)
                    if(NOT LUGIZMO_DF_UCI_DOWNLOAD_CODE EQUAL 0)
                        file(REMOVE "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_ARCHIVE}")
                        message(FATAL_ERROR
                                "Failed to download the UCI household-power dataset: "
                                "${LUGIZMO_DF_UCI_DOWNLOAD_MESSAGE}")
                    endif()
                endif()

                file(ARCHIVE_EXTRACT
                        INPUT "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_ARCHIVE}"
                        DESTINATION "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DIR}")
            endif()

            if(NOT EXISTS "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DATASET}")
                message(FATAL_ERROR
                        "The UCI archive did not contain household_power_consumption.txt")
            endif()
        endif()

        file(TO_CMAKE_PATH "${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DATASET}"
             LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DATASET)
        target_compile_definitions(LuDataFrameBenchmarks PRIVATE
                LUGIZMO_DF_BENCHMARK_UCI_HOUSEHOLD_POWER=1
                LUGIZMO_DF_UCI_HOUSEHOLD_POWER_PATH="${LUGIZMO_DF_UCI_HOUSEHOLD_POWER_DATASET}")
    else()
        target_compile_definitions(LuDataFrameBenchmarks PRIVATE
                LUGIZMO_DF_BENCHMARK_UCI_HOUSEHOLD_POWER=0
                LUGIZMO_DF_UCI_HOUSEHOLD_POWER_PATH="")
    endif()

    target_link_libraries(LuDataFrameBenchmarks PRIVATE Lugizmo::DataFrame benchmark::benchmark)
    lugizmo_df_apply_build_options(LuDataFrameBenchmarks)

endif()
