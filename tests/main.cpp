#include <iostream>

#include "Check.h"

void runStringUtilsTests();
void runDateTests();
void runVisitTests();
void runPetTests();
void runOwnerTests();
void runClinicTests();
void runFinancialReportTests();
void runCsvUtilsTests();
void runRepositoryTests();
void runConsoleInputTests();
void runMenuTests();

int main() {
    runStringUtilsTests();
    runDateTests();
    runVisitTests();
    runPetTests();
    runOwnerTests();
    runClinicTests();
    runFinancialReportTests();
    runCsvUtilsTests();
    runRepositoryTests();
    runConsoleInputTests();
    runMenuTests();

    std::cout << test::passed << " passed, " << test::failed << " failed\n";
    return test::failed == 0 ? 0 : 1;
}
