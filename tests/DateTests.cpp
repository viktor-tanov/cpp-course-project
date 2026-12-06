#include <sstream>

#include "Check.h"
#include "model/Date.h"

void runDateTests() {
    Date defaultDate;
    CHECK(defaultDate.getDay() == 1 && defaultDate.getMonth() == 1 && defaultDate.getYear() == 2000);
    Date visitDay(17, 11, 2026);
    CHECK(visitDay.getDay() == 17 && visitDay.getMonth() == 11 && visitDay.getYear() == 2026);

    CHECK(Date::isLeapYear(2024));
    CHECK(!Date::isLeapYear(2025));
    CHECK(!Date::isLeapYear(1900));
    CHECK(Date::isLeapYear(2000));

    CHECK(Date::daysInMonth(1, 2026) == 31);
    CHECK(Date::daysInMonth(4, 2026) == 30);
    CHECK(Date::daysInMonth(2, 2024) == 29);
    CHECK(Date::daysInMonth(2, 2025) == 28);

    CHECK(Date::isValid(29, 2, 2024));
    CHECK(!Date::isValid(29, 2, 2025));
    CHECK(!Date::isValid(31, 4, 2026));
    CHECK(!Date::isValid(0, 1, 2026));
    CHECK(!Date::isValid(1, 0, 2026));
    CHECK(!Date::isValid(1, 13, 2026));
    CHECK(!Date::isValid(1, 1, 1899));
    CHECK(!Date::isValid(1, 1, 2101));
    CHECK(Date::isValid(1, 1, 1900));
    CHECK(Date::isValid(31, 12, 2100));
    CHECK_THROWS(Date(31, 2, 2026));
    CHECK_THROWS(Date(-1, 5, 2026));

    CHECK(Date::parse("2026-03-05") == Date(5, 3, 2026));
    CHECK(Date::parse("2024-02-29") == Date(29, 2, 2024));
    CHECK_THROWS(Date::parse("2026-02-30"));
    CHECK_THROWS(Date::parse("05.03.2026"));
    CHECK_THROWS(Date::parse("2026-3-5"));
    CHECK_THROWS(Date::parse("2026-03-05x"));
    CHECK_THROWS(Date::parse("+026-03-05"));
    CHECK_THROWS(Date::parse("abcd-ef-gh"));
    CHECK_THROWS(Date::parse(""));

    CHECK(Date(31, 12, 2025) < Date(1, 1, 2026));
    CHECK(Date(28, 2, 2026) < Date(1, 3, 2026));
    CHECK(Date(1, 2, 2026) < Date(2, 2, 2026));
    CHECK(!(Date(1, 1, 2026) < Date(1, 1, 2026)));
    CHECK(!(Date(2, 1, 2026) < Date(1, 1, 2026)));
    CHECK(Date(1, 1, 2026) <= Date(1, 1, 2026));
    CHECK(Date(1, 1, 2026) <= Date(2, 1, 2026));
    CHECK(!(Date(2, 1, 2026) <= Date(1, 1, 2026)));
    CHECK(Date(5, 3, 2026) == Date(5, 3, 2026));
    CHECK(!(Date(5, 3, 2026) == Date(5, 3, 2025)));

    Date changed(1, 1, 2026);
    changed.setDate(29, 2, 2024);
    CHECK(changed == Date(29, 2, 2024));
    CHECK_THROWS(changed.setDate(30, 2, 2024));
    CHECK(changed == Date(29, 2, 2024));

    CHECK(Date(5, 3, 2026).toString() == "2026-03-05");
    std::ostringstream out;
    out << Date(5, 3, 2026);
    CHECK(out.str() == "2026-03-05");
}
