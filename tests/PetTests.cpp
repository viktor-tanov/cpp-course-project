#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

#include "Check.h"
#include "model/Pet.h"

void runPetTests() {
    const std::string chip = "642123456789012";

    Pet blank;
    CHECK(blank.getAge() == 0);
    CHECK(blank.getName().empty());
    CHECK(blank.getHistory().empty());

    Pet rex("Rex", "Dog", "German Shepherd", 5, chip, 1);
    CHECK(rex.getName() == "Rex");
    CHECK(rex.getSpecies() == "Dog");
    CHECK(rex.getBreed() == "German Shepherd");
    CHECK(rex.getAge() == 5);
    CHECK(rex.getMicrochip() == chip);
    CHECK(rex.getOwnerId() == 1);

    CHECK(Pet::isValidMicrochip(chip));
    CHECK(!Pet::isValidMicrochip("64212345678901"));
    CHECK(!Pet::isValidMicrochip("6421234567890123"));
    CHECK(!Pet::isValidMicrochip("64212345678901A"));
    CHECK_THROWS(Pet("", "Dog", "", 5, chip, 1));
    CHECK_THROWS(Pet("Rex", "  ", "", 5, chip, 1));
    CHECK_THROWS(Pet("Rex", "Dog", "", -1, chip, 1));
    CHECK_THROWS(Pet("Rex", "Dog", "", 101, chip, 1));
    CHECK_THROWS(Pet("Rex", "Dog", "", 5, "123", 1));
    CHECK_THROWS(Pet("Rex", "Dog", "", 5, chip, 0));
    CHECK_THROWS(rex.setAge(200));
    CHECK(rex.getAge() == 5);

    rex.addVisit(Visit(Date(17, 11, 2026), "Otitis", "Exam", 65.0, "Ear drops", chip));
    CHECK(rex.getHistory().size() == 1);
    CHECK(rex.getHistory()[0].getDiagnosis() == "Otitis");
    CHECK_THROWS(rex.addVisit(Visit(Date(), "Otitis", "Exam", 65.0, "", "999999999999999")));
    CHECK(rex.getHistory().size() == 1);

    Pet max("Max", "Cat", "", 3, "111111111111111", 1);
    Pet bella("bella", "Dog", "", 9, "222222222222222", 1);
    Pet olderMax("Max", "Dog", "", 7, "333333333333333", 1);
    CHECK(max < rex);
    CHECK(bella < max);
    CHECK(max < olderMax);
    CHECK(!(rex < max));

    std::vector<Pet> pets = {rex, olderMax, bella, max};
    std::sort(pets.begin(), pets.end());
    CHECK(pets[0].getName() == "bella" && pets[1].getAge() == 3 && pets[2].getAge() == 7 && pets[3].getName() == "Rex");

    std::sort(pets.begin(), pets.end(), [](const Pet& a, const Pet& b) { return a.getAge() < b.getAge(); });
    CHECK(pets[0].getAge() == 3 && pets[3].getAge() == 9);

    auto found = std::find_if(pets.begin(), pets.end(), [&chip](const Pet& p) { return p.getMicrochip() == chip; });
    CHECK(found != pets.end() && found->getName() == "Rex");

    std::ostringstream out;
    out << rex;
    const std::string card = out.str();
    CHECK(card.find("Rex") != std::string::npos);
    CHECK(card.find(chip) != std::string::npos);
    CHECK(card.find("Otitis") != std::string::npos);
}
