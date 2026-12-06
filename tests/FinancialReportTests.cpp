#include <sstream>
#include <string>
#include <vector>

#include "Check.h"
#include "service/FinancialReport.h"

void runFinancialReportTests() {
    FinancialReport empty;
    CHECK(empty.isAllTime());
    CHECK(empty.getVisitCount() == 0);
    CHECK(empty.getTotalRevenue() == 0.0);
    CHECK(empty.getAveragePrice() == 0.0);

    const std::string chip = "642123456789012";
    std::vector<Visit> visits = {
        Visit(Date(1, 10, 2026), "Healthy", "Vaccination", 40.0, "", chip),
        Visit(Date(10, 11, 2026), "Otitis", "Exam", 65.0, "Ear drops", chip),
        Visit(Date(30, 11, 2026), "Follow-up", "Exam", 30.5, "", chip),
        Visit(Date(1, 12, 2026), "Healthy", "Exam", 20.0, "", chip),
    };

    FinancialReport allTime(visits);
    CHECK(allTime.isAllTime());
    CHECK(allTime.getVisitCount() == 4);
    CHECK(allTime.getTotalRevenue() == 155.5);
    CHECK(allTime.getAveragePrice() == 38.875);

    FinancialReport november(visits, Date(1, 11, 2026), Date(30, 11, 2026));
    CHECK(!november.isAllTime());
    CHECK(november.getFrom() == Date(1, 11, 2026));
    CHECK(november.getTo() == Date(30, 11, 2026));
    CHECK(november.getVisitCount() == 2);
    CHECK(november.getTotalRevenue() == 95.5);
    CHECK(november.getAveragePrice() == 47.75);

    FinancialReport oneDay(visits, Date(10, 11, 2026), Date(10, 11, 2026));
    CHECK(oneDay.getVisitCount() == 1 && oneDay.getTotalRevenue() == 65.0);

    FinancialReport noVisits(visits, Date(1, 1, 2025), Date(31, 12, 2025));
    CHECK(noVisits.getVisitCount() == 0);
    CHECK(noVisits.getAveragePrice() == 0.0);

    CHECK_THROWS(FinancialReport(visits, Date(30, 11, 2026), Date(1, 11, 2026)));

    std::ostringstream periodText;
    periodText << november;
    CHECK(periodText.str().find("2026-11-01 to 2026-11-30") != std::string::npos);
    CHECK(periodText.str().find("95.50 EUR") != std::string::npos);
    CHECK(periodText.str().find("47.75 EUR") != std::string::npos);

    std::ostringstream allTimeText;
    allTimeText << allTime;
    CHECK(allTimeText.str().find("all time") != std::string::npos);
    CHECK(allTimeText.str().find("155.50 EUR") != std::string::npos);
    CHECK(allTimeText.str().find("38.88 EUR") != std::string::npos);
}
