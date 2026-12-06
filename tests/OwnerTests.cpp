#include <sstream>
#include <string>

#include "Check.h"
#include "model/Owner.h"

void runOwnerTests() {
    Owner blank;
    CHECK(blank.getId() == 0);
    CHECK(blank.getPets().empty());

    Owner ivan(1, "Ivan Petrov", "+359888123456", "12 Vitosha Blvd, Sofia");
    CHECK(ivan.getId() == 1);
    CHECK(ivan.getName() == "Ivan Petrov");
    CHECK(ivan.getPhone() == "+359888123456");
    CHECK(ivan.getAddress() == "12 Vitosha Blvd, Sofia");

    CHECK(Owner::isValidPhone("+359888123456"));
    CHECK(Owner::isValidPhone("0888123456"));
    CHECK(Owner::isValidPhone("1234567"));
    CHECK(!Owner::isValidPhone("123456"));
    CHECK(!Owner::isValidPhone("1234567890123456"));
    CHECK(!Owner::isValidPhone("+"));
    CHECK(!Owner::isValidPhone(""));
    CHECK(!Owner::isValidPhone("++359888123456"));
    CHECK(!Owner::isValidPhone("0888 123 456"));
    CHECK(!Owner::isValidPhone("abcdefgh"));

    CHECK_THROWS(Owner(0, "Ivan", "0888123456", "Sofia"));
    CHECK_THROWS(Owner(1, " ", "0888123456", "Sofia"));
    CHECK_THROWS(Owner(1, "Ivan", "12", "Sofia"));
    CHECK_THROWS(Owner(1, "Ivan", "0888123456", ""));

    const std::string chip = "642123456789012";
    ivan.addPet(Pet("Rex", "Dog", "German Shepherd", 5, chip, 1));
    CHECK(ivan.getPets().size() == 1);
    CHECK_THROWS(ivan.addPet(Pet("Tom", "Cat", "", 2, "111111111111111", 2)));
    CHECK_THROWS(ivan.addPet(Pet("Rex2", "Dog", "", 1, chip, 1)));
    CHECK(ivan.getPets().size() == 1);

    Pet* rex = ivan.findPet(chip);
    CHECK(rex != nullptr && rex->getName() == "Rex");
    CHECK(ivan.findPet("000000000000000") == nullptr);

    rex->addVisit(Visit(Date(17, 11, 2026), "Otitis", "Exam", 65.0, "", chip));
    CHECK(ivan.getPets()[0].getHistory().size() == 1);

    const Owner& readOnly = ivan;
    const Pet* constRex = readOnly.findPet(chip);
    CHECK(constRex != nullptr && constRex->getHistory().size() == 1);

    std::ostringstream out;
    out << ivan;
    CHECK(out.str().find("Ivan Petrov") != std::string::npos);
    CHECK(out.str().find("Rex") != std::string::npos);
}
