# Third-Party Notices

## Individual Household Electric Power Consumption

The optional real-data benchmark downloads and processes the following dataset:

- **Title:** Individual Household Electric Power Consumption
- **Creators:** Georges Hebrail and Alice Berard
- **Source:** UCI Machine Learning Repository
- **DOI:** https://doi.org/10.24432/C58K54
- **Dataset page:** https://archive.ics.uci.edu/dataset/235/individual%2Bhousehold%2Bel
- **License:** Creative Commons Attribution 4.0 International (CC BY 4.0)
- **License text:** https://creativecommons.org/licenses/by/4.0/legalcode

The dataset is not part of the Lugizmo DataFrame source distribution. It is
downloaded only when `LUGIZMO_DF_BENCHMARK_UCI_HOUSEHOLD_POWER` is enabled.

For the benchmark, the original text data is parsed into a Lugizmo DataFrame.
The date and time fields are not imported, and records with missing numeric
measurements are omitted. The downloaded source file itself is not modified.

The dataset remains licensed under CC BY 4.0 and is not covered by the Lugizmo
DataFrame project license.
