#include <exception>
#include <iostream>
#include <string>
#include <vector>

#include "persistence/ClinicRepository.h"
#include "ui/ConsoleInput.h"
#include "ui/Menu.h"

int main() {
    ClinicRepository repository("data");
    std::vector<std::string> warnings;
    Clinic clinic;

    try {
        clinic = repository.load(warnings);
    } catch (const std::exception& error) {
        std::cerr << "Cannot load the clinic data: " << error.what() << "\n";
        return 1;
    }

    for (const std::string& warning : warnings) {
        std::cout << "Warning: " << warning << "\n";
    }

    ConsoleInput input;
    Menu menu(clinic, repository, input);
    menu.run();
    return 0;
}
