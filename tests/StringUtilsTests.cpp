#include "Check.h"
#include "util/StringUtils.h"

void runStringUtilsTests() {
    CHECK(util::trim("  Rex  ") == "Rex");
    CHECK(util::trim("\tIvan Petrov\r\n") == "Ivan Petrov");
    CHECK(util::trim("   ").empty());
    CHECK(util::trim("").empty());
    CHECK(util::trim("a") == "a");

    CHECK(util::toLower("IvAn PETROV") == "ivan petrov");
    CHECK(util::toLower("rex 123") == "rex 123");

    CHECK(util::isDigits("642123456789012"));
    CHECK(util::isDigits("0"));
    CHECK(!util::isDigits(""));
    CHECK(!util::isDigits("12a4"));
    CHECK(!util::isDigits("-5"));
    CHECK(!util::isDigits(" 12"));

    CHECK(util::parseInt("42") == 42);
    CHECK(util::parseInt("007") == 7);
    CHECK_THROWS(util::parseInt("12a"));
    CHECK_THROWS(util::parseInt("-5"));
    CHECK_THROWS(util::parseInt(""));
    CHECK_THROWS(util::parseInt("99999999999"));

    CHECK(util::parseDouble("65.50") == 65.5);
    CHECK(util::parseDouble("40") == 40.0);
    CHECK_THROWS(util::parseDouble("65abc"));
    CHECK_THROWS(util::parseDouble("abc"));
    CHECK_THROWS(util::parseDouble(""));
}
