#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "Check.h"
#include "persistence/ClinicRepository.h"

namespace fs = std::filesystem;

namespace {

void writeText(const fs::path& path, const std::string& text) {
    std::ofstream file(path);
    file << text;
}

std::string firstLine(const fs::path& path) {
    std::ifstream file(path);
    std::string line;
    std::getline(file, line);
    return line;
}

bool hasWarningContaining(const std::vector<std::string>& warnings, const std::string& text) {
    for (const std::string& warning : warnings) {
        if (warning.find(text) != std::string::npos) {
            return true;
        }
    }
    return false;
}

}

void runRepositoryTests() {
    const fs::path dir = fs::temp_directory_path() / "vetclinic_repository_test";
    fs::remove_all(dir);

    ClinicRepository defaultRepository;
    CHECK(defaultRepository.getDirectory() == "data");
    CHECK_THROWS(ClinicRepository("  "));

    ClinicRepository repository(dir.string());
    std::vector<std::string> warnings;
    Clinic empty = repository.load(warnings);
    CHECK(empty.getOwners().empty());
    CHECK(warnings.empty());

    const std::string rexChip = "642123456789012";
    const std::string tomChip = "642000000000001";
    Clinic clinic;
    int ivan = clinic.addOwner("Ivan Petrov", "+359888123456", "12 Vitosha Blvd, Sofia");
    int maria = clinic.addOwner("Maria Ivanova", "0877111222", "Plovdiv");
    clinic.addPet(ivan, Pet("Rex", "Dog", "German Shepherd", 5, rexChip, ivan));
    clinic.addPet(maria, Pet("Tom", "Cat", "", 2, tomChip, maria));
    clinic.addVisit(rexChip, Visit(Date(10, 11, 2026), "Otitis", "Exam, ear cleaning", 65.0, "Ear drops", rexChip));
    clinic.addVisit(rexChip, Visit(Date(20, 11, 2026), "Follow-up", "Exam", 80.5, "", rexChip));
    clinic.addVisit(tomChip, Visit(Date(1, 10, 2026), "Healthy", "Vaccination", 40.0, "", tomChip));

    repository.save(clinic);
    CHECK(fs::exists(dir / "owners.csv") && fs::exists(dir / "pets.csv") && fs::exists(dir / "visits.csv"));
    CHECK(!fs::exists(dir / "owners.csv.tmp"));
    CHECK(firstLine(dir / "owners.csv") == "id;name;phone;address");

    Clinic loaded = repository.load(warnings);
    CHECK(warnings.empty());
    CHECK(loaded.getOwners().size() == 2);
    CHECK(loaded.getNextOwnerId() == 3);
    CHECK(loaded.findOwnerById(1)->getAddress() == "12 Vitosha Blvd, Sofia");
    const Pet* rex = loaded.findPetByMicrochip(rexChip);
    CHECK(rex != nullptr && rex->getBreed() == "German Shepherd" && rex->getAge() == 5 && rex->getOwnerId() == 1);
    CHECK(loaded.findPetByMicrochip(tomChip)->getBreed().empty());
    CHECK(rex->getHistory().size() == 2);
    CHECK(rex->getHistory()[0].getServices() == "Exam, ear cleaning");
    CHECK(rex->getHistory()[1].getPrice() == 80.5);
    CHECK(rex->getHistory()[1].getTreatment().empty());
    CHECK(loaded.getAllVisits().size() == 3);

    Clinic unsafe;
    unsafe.addOwner("Bad;Name", "0888000000", "Sofia");
    CHECK_THROWS(repository.save(unsafe));
    CHECK(repository.load(warnings).getOwners().size() == 2);

    writeText(dir / "owners.csv",
              "id;name;phone;address\n"
              "1;Ivan Petrov;+359888123456;Sofia\r\n"
              "x;Bad Id;0888000000;Sofia\n"
              "2;Too;few\n"
              "\n"
              "3;Bad Phone;12;Sofia\n"
              "1;Duplicate Id;0888000000;Sofia\n"
              "4;Maria;0877111222;Plovdiv\n");
    writeText(dir / "pets.csv",
              "microchip;ownerId;name;species;breed;age\n"
              "642123456789012;1;Rex;Dog;;5\n"
              "642000000000001;99;Ghost;Cat;;2\n"
              "642123456789012;4;Copy;Dog;;3\n"
              "642000000000002;4;Old;Cat;;150\n"
              "642000000000003;4;Luna;Cat;;4\n");
    writeText(dir / "visits.csv",
              "microchip;date;diagnosis;services;price;treatment\n"
              "642123456789012;2026-11-10;Otitis;Exam;65.00;Drops\n"
              "642123456789012;2026-02-30;Bad Date;Exam;10.00;\n"
              "642123456789012;2026-11-11;Negative;Exam;-5;\n"
              "642123456789012;2026-11-12;Text Price;Exam;65abc;\n"
              "642123456789012;2026-11-13;Not A Number;Exam;nan;\n"
              "999999999999999;2026-11-14;Unknown Pet;Exam;10.00;\n"
              "642000000000003;2026-11-15;Healthy;Exam;30.00;\n");

    Clinic recovered = repository.load(warnings);
    CHECK(recovered.getOwners().size() == 2);
    CHECK(recovered.findOwnerById(1) != nullptr && recovered.findOwnerById(4) != nullptr);
    CHECK(recovered.findPetByMicrochip("642123456789012") != nullptr);
    CHECK(recovered.findPetByMicrochip("642000000000003") != nullptr);
    CHECK(recovered.findPetByMicrochip("642000000000002") == nullptr);
    CHECK(recovered.getAllVisits().size() == 2);
    CHECK(hasWarningContaining(warnings, "owners.csv line 3 skipped"));
    CHECK(hasWarningContaining(warnings, "owners.csv line 4 skipped: expected 4 columns, found 3"));
    CHECK(hasWarningContaining(warnings, "pets.csv line 3 skipped: No owner with id 99"));
    CHECK(hasWarningContaining(warnings, "visits.csv line 3 skipped: Invalid date"));
    CHECK(hasWarningContaining(warnings, "visits.csv line 7 skipped: No pet with microchip"));
    CHECK(warnings.size() == 15);
    CHECK(fs::exists(dir / "owners.csv.bak"));
    CHECK(fs::exists(dir / "pets.csv.bak"));
    CHECK(fs::exists(dir / "visits.csv.bak"));

    fs::remove_all(dir);
}
