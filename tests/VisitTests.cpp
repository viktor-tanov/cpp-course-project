#include <cmath>
#include <limits>
#include <sstream>
#include <string>

#include "Check.h"
#include "model/Visit.h"

void runVisitTests() {
    Visit blank;
    CHECK(blank.getDate() == Date());
    CHECK(blank.getDiagnosis().empty());
    CHECK(blank.getPrice() == 0.0);

    Visit visit(Date(17, 11, 2026), "Otitis", "Exam, ear cleaning", 65.0, "Ear drops for 7 days",
                "642123456789012");
    CHECK(visit.getDate() == Date(17, 11, 2026));
    CHECK(visit.getDiagnosis() == "Otitis");
    CHECK(visit.getServices() == "Exam, ear cleaning");
    CHECK(visit.getPrice() == 65.0);
    CHECK(visit.getTreatment() == "Ear drops for 7 days");
    CHECK(visit.getPetMicrochip() == "642123456789012");

    CHECK_THROWS(Visit(Date(), "Otitis", "Exam", 0.0, "", "642123456789012"));
    CHECK_THROWS(Visit(Date(), "Otitis", "Exam", -10.0, "", "642123456789012"));
    CHECK_THROWS(Visit(Date(), "", "Exam", 10.0, "", "642123456789012"));
    CHECK_THROWS(Visit(Date(), "Otitis", "   ", 10.0, "", "642123456789012"));

    visit.setPrice(80.5);
    CHECK(visit.getPrice() == 80.5);
    CHECK_THROWS(visit.setPrice(0.0));
    CHECK_THROWS(visit.setPrice(std::nan("")));
    CHECK_THROWS(visit.setPrice(std::numeric_limits<double>::infinity()));
    CHECK(visit.getPrice() == 80.5);
    CHECK_THROWS(visit.setDiagnosis("  "));
    visit.setDiagnosis("Healthy");
    CHECK(visit.getDiagnosis() == "Healthy");
    visit.setDate(Date(1, 12, 2026));
    CHECK(visit.getDate() == Date(1, 12, 2026));
    visit.setTreatment("");
    CHECK(visit.getTreatment().empty());

    std::ostringstream out;
    out << visit;
    const std::string sheet = out.str();
    CHECK(sheet.find("2026-12-01") != std::string::npos);
    CHECK(sheet.find("Healthy") != std::string::npos);
    CHECK(sheet.find("Exam, ear cleaning") != std::string::npos);
    CHECK(sheet.find("80.50") != std::string::npos);
}
