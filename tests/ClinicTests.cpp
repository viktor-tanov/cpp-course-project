#include <string>
#include <vector>

#include "Check.h"
#include "service/Clinic.h"

void runClinicTests() {
    Clinic clinic;
    CHECK(clinic.getOwners().empty());
    CHECK(clinic.getNextOwnerId() == 1);

    int ivanId = clinic.addOwner("Ivan Petrov", "+359888123456", "12 Vitosha Blvd, Sofia");
    int mariaId = clinic.addOwner("Maria Ivanova", "0877111222", "5 Rakovski St, Plovdiv");
    CHECK(ivanId == 1 && mariaId == 2);
    CHECK_THROWS(clinic.addOwner("", "0877111222", "Sofia"));
    CHECK(clinic.addOwner("Georgi Dimitrov", "0899000111", "Varna") == 3);

    const std::string rexChip = "642123456789012";
    const std::string tomChip = "642000000000001";
    const std::string bellaChip = "642000000000002";
    clinic.addPet(ivanId, Pet("Rex", "Dog", "German Shepherd", 5, rexChip, ivanId));
    clinic.addPet(mariaId, Pet("Tom", "Cat", "Siamese", 2, tomChip, mariaId));
    clinic.addPet(mariaId, Pet("bella", "Dog", "Beagle", 9, bellaChip, mariaId));
    CHECK_THROWS(clinic.addPet(99, Pet("Ghost", "Cat", "", 1, "642000000000009", 99)));
    CHECK_THROWS(clinic.addPet(3, Pet("Copy", "Dog", "", 1, rexChip, 3)));
    CHECK(clinic.microchipExists(rexChip));
    CHECK(!clinic.microchipExists("000000000000000"));

    const Pet* tom = clinic.findPetByMicrochip(tomChip);
    CHECK(tom != nullptr && tom->getName() == "Tom");
    CHECK(clinic.findPetByMicrochip("000000000000000") == nullptr);
    CHECK(clinic.findOwnerById(2) != nullptr && clinic.findOwnerById(2)->getPets().size() == 2);
    CHECK(clinic.findOwnerById(42) == nullptr);

    std::vector<Owner> found = clinic.findOwnersByName("iva");
    CHECK(found.size() == 2);
    CHECK(clinic.findOwnersByName("  PETROV ").size() == 1);
    CHECK(clinic.findOwnersByName("Smith").empty());

    std::vector<Pet> byName = clinic.getPetsSortedByName();
    CHECK(byName.size() == 3);
    CHECK(byName[0].getName() == "bella" && byName[1].getName() == "Rex" && byName[2].getName() == "Tom");
    std::vector<Pet> byAge = clinic.getPetsSortedByAge();
    CHECK(byAge[0].getAge() == 2 && byAge[1].getAge() == 5 && byAge[2].getAge() == 9);

    clinic.addVisit(rexChip, Visit(Date(10, 11, 2026), "Otitis", "Exam", 65.0, "Ear drops", rexChip));
    clinic.addVisit(tomChip, Visit(Date(1, 10, 2026), "Healthy", "Vaccination", 40.0, "", tomChip));
    clinic.addVisit(rexChip, Visit(Date(20, 11, 2026), "Follow-up", "Exam", 30.0, "", rexChip));
    CHECK_THROWS(clinic.addVisit("000000000000000", Visit(Date(), "X", "Exam", 10.0, "", "000000000000000")));
    CHECK(clinic.findPetByMicrochip(rexChip)->getHistory().size() == 2);

    std::vector<Visit> all = clinic.getAllVisits();
    CHECK(all.size() == 3);
    CHECK(all[0].getDate() == Date(1, 10, 2026) && all[2].getDate() == Date(20, 11, 2026));

    std::vector<Visit> november = clinic.visitsBetween(Date(1, 11, 2026), Date(30, 11, 2026));
    CHECK(november.size() == 2);
    CHECK(november[0].getDiagnosis() == "Otitis");
    CHECK(clinic.visitsBetween(Date(10, 11, 2026), Date(10, 11, 2026)).size() == 1);
    CHECK(clinic.visitsBetween(Date(1, 1, 2025), Date(31, 12, 2025)).empty());
    CHECK_THROWS(clinic.visitsBetween(Date(30, 11, 2026), Date(1, 11, 2026)));

    Owner loaded(7, "Loaded Owner", "0888000000", "Ruse");
    loaded.addPet(Pet("Luna", "Cat", "", 4, "642000000000007", 7));
    Clinic fromFile(std::vector<Owner>{loaded});
    CHECK(fromFile.getOwners().size() == 1);
    CHECK(fromFile.getNextOwnerId() == 8);
    CHECK(fromFile.addOwner("New Owner", "0888999999", "Burgas") == 8);
    CHECK_THROWS(fromFile.addOwner(loaded));

    Owner sameChipOwner(21, "Same Chip", "0888000001", "Ruse");
    sameChipOwner.addPet(Pet("Luna2", "Cat", "", 1, "642000000000007", 21));
    CHECK_THROWS(fromFile.addOwner(sameChipOwner));
    CHECK(fromFile.findOwnerById(21) == nullptr);
}
