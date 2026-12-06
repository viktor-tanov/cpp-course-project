#include <string>
#include <vector>

#include "Check.h"
#include "persistence/CsvUtils.h"

void runCsvUtilsTests() {
    std::vector<std::string> fields = csv::split("1;Ivan Petrov;+359888123456;12 Vitosha Blvd, Sofia");
    CHECK(fields.size() == 4);
    CHECK(fields[1] == "Ivan Petrov");
    CHECK(fields[3] == "12 Vitosha Blvd, Sofia");

    CHECK(csv::split("a;;b").size() == 3);
    CHECK(csv::split("a;;b")[1].empty());
    CHECK(csv::split("a;b;").size() == 3);
    CHECK(csv::split("a;b;")[2].empty());
    CHECK(csv::split("").size() == 1);

    CHECK(csv::join({"1", "Rex", "", "5"}) == "1;Rex;;5");
    CHECK(csv::split(csv::join({"x", "", "y, z"})) == std::vector<std::string>({"x", "", "y, z"}));

    CHECK(csv::isSafeField("12 Vitosha Blvd, Sofia"));
    CHECK(!csv::isSafeField("a;b"));
    CHECK(!csv::isSafeField("line\nbreak"));
    CHECK_THROWS(csv::join({"ok", "bad;field"}));
}
