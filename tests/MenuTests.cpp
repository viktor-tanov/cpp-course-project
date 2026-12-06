#include <filesystem>
#include <sstream>
#include <string>
#include <vector>

#include "Check.h"
#include "ui/Menu.h"

namespace fs = std::filesystem;

void runMenuTests() {
    const fs::path dir = fs::temp_directory_path() / "vetclinic_menu_test";
    fs::remove_all(dir);

    std::istringstream script(
        "1\nIvan Petrov\n0888\n+359888123456\n12 Vitosha Blvd, Sofia\n"
        "2\n1\n642123456789012\nRex\nDog\nGerman Shepherd\n5\n"
        "2\n1\n642123456789012\n"
        "3\n642123456789012\n2026-11-17\nOtitis\nExam, ear cleaning\nEar drops\n65.50\n"
        "3\n000000000000000\n"
        "5\nivan\n"
        "6\n642123456789012\n"
        "7\n2\n"
        "8\n2026-11-01\n2026-11-30\n"
        "8\n2026-12-01\n2026-11-01\n"
        "9\n1\n"
        "42\n"
        "0\n");
    std::ostringstream out;

    Clinic clinic;
    ClinicRepository repository(dir.string());
    ConsoleInput input(script, out);
    Menu menu(clinic, repository, input, out);
    menu.run();

    const std::string screen = out.str();
    CHECK(screen.find("Owner registered with id 1") != std::string::npos);
    CHECK(screen.find("Invalid phone number.") != std::string::npos);
    CHECK(screen.find("Rex was registered.") != std::string::npos);
    CHECK(screen.find("is already registered") != std::string::npos);
    CHECK(screen.find("Visit recorded.") != std::string::npos);
    CHECK(screen.find("No pet with microchip 000000000000000") != std::string::npos);
    CHECK(screen.find("1 owner(s) found") != std::string::npos);
    CHECK(screen.find("=== Pet card ===") != std::string::npos);
    CHECK(screen.find("1 visit(s) between 2026-11-01 and 2026-11-30") != std::string::npos);
    CHECK(screen.find("Error: The start date must not be after the end date") != std::string::npos);
    CHECK(screen.find("Total revenue:  65.50 EUR") != std::string::npos);
    CHECK(screen.find("from 0 to 9") != std::string::npos);
    CHECK(screen.find("Goodbye!") != std::string::npos);

    CHECK(clinic.getOwners().size() == 1);
    CHECK(clinic.findPetByMicrochip("642123456789012")->getHistory().size() == 1);

    std::vector<std::string> warnings;
    Clinic saved = repository.load(warnings);
    CHECK(warnings.empty());
    CHECK(saved.getOwners().size() == 1);
    CHECK(saved.getAllVisits().size() == 1);

    std::istringstream cutOff("1\nMaria\n");
    std::ostringstream cutOffOut;
    ConsoleInput cutOffInput(cutOff, cutOffOut);
    Menu cutOffMenu(clinic, repository, cutOffInput, cutOffOut);
    cutOffMenu.run();
    CHECK(cutOffOut.str().find("Input closed. Goodbye!") != std::string::npos);
    CHECK(clinic.getOwners().size() == 1);

    fs::remove_all(dir);
}
