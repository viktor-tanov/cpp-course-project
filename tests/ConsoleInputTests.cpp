#include <sstream>
#include <string>

#include "Check.h"
#include "model/Pet.h"
#include "ui/ConsoleInput.h"

void runConsoleInputTests() {
    std::istringstream in("abc\n-3\n150\n  42  \n");
    std::ostringstream out;
    ConsoleInput input(in, out);
    CHECK(input.readInt("Age: ", 0, 100) == 42);
    CHECK(out.str().find("from 0 to 100") != std::string::npos);

    std::istringstream textIn("\n   \nbad;text\n  Rex  \n");
    std::ostringstream textOut;
    ConsoleInput textInput(textIn, textOut);
    CHECK(textInput.readText("Name: ") == "Rex");
    CHECK(textOut.str().find("required") != std::string::npos);
    CHECK(textOut.str().find("';' is not allowed") != std::string::npos);

    std::istringstream optionalIn("\n");
    std::ostringstream optionalOut;
    ConsoleInput optionalInput(optionalIn, optionalOut);
    CHECK(optionalInput.readOptionalText("Breed: ").empty());

    std::istringstream priceIn("0\n-5\n12.345\nabc\n1e3\n65.5\n");
    std::ostringstream priceOut;
    ConsoleInput priceInput(priceIn, priceOut);
    CHECK(priceInput.readPrice("Price: ") == 65.5);
    CHECK(ConsoleInput::isPriceText("45"));
    CHECK(ConsoleInput::isPriceText("45.50"));
    CHECK(!ConsoleInput::isPriceText("45."));
    CHECK(!ConsoleInput::isPriceText(".5"));
    CHECK(!ConsoleInput::isPriceText("4.555"));
    CHECK(!ConsoleInput::isPriceText("12345678"));

    std::istringstream dateIn("17.11.2026\n2026-02-30\n2026-11-17\n");
    std::ostringstream dateOut;
    ConsoleInput dateInput(dateIn, dateOut);
    CHECK(dateInput.readDate("Date: ") == Date(17, 11, 2026));

    std::istringstream chipIn("123\n642123456789012\n");
    std::ostringstream chipOut;
    ConsoleInput chipInput(chipIn, chipOut);
    CHECK(chipInput.readMatching("Chip: ", Pet::isValidMicrochip, "Bad chip.") == "642123456789012");
    CHECK(chipOut.str().find("Bad chip. Please try again.") != std::string::npos);

    std::istringstream closedIn("");
    std::ostringstream closedOut;
    ConsoleInput closedInput(closedIn, closedOut);
    CHECK_THROWS(closedInput.readInt("Choice: ", 0, 9));
    CHECK(std::string(InputClosed().what()) == "Input was closed");
    CHECK(std::string(InputClosed("Stopped").what()) == "Stopped");
}
