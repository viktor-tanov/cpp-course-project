#include "ui/Menu.h"

#include <exception>
#include <iostream>

#include "service/FinancialReport.h"

Menu::Menu(Clinic& clinic, const ClinicRepository& repository, ConsoleInput& input)
    : Menu(clinic, repository, input, std::cout) {}

Menu::Menu(Clinic& clinic, const ClinicRepository& repository, ConsoleInput& input, std::ostream& out)
    : m_clinic(clinic), m_repository(repository), m_input(input), m_out(out) {}

void Menu::run() {
    m_out << "Welcome to the Vet Clinic Management System\n";
    while (true) {
        try {
            printMainMenu();
            int choice = m_input.readInt("Choose an option: ", 0, 9);
            if (!handleChoice(choice)) {
                m_out << "Goodbye!\n";
                return;
            }
        } catch (const InputClosed&) {
            m_out << "\nInput closed. Goodbye!\n";
            return;
        } catch (const std::exception& error) {
            m_out << "Error: " << error.what() << "\n";
        }
    }
}

void Menu::printMainMenu() {
    m_out << "\n========== MAIN MENU ==========\n"
          << " 1. Register owner\n"
          << " 2. Register pet\n"
          << " 3. Record visit\n"
          << " 4. List all owners\n"
          << " 5. Search owners by name\n"
          << " 6. Find pet by microchip\n"
          << " 7. List all pets (sorted)\n"
          << " 8. Visits in a date range\n"
          << " 9. Financial report\n"
          << " 0. Exit\n"
          << "===============================\n";
}

bool Menu::handleChoice(int choice) {
    switch (choice) {
        case 1: registerOwner(); break;
        case 2: registerPet(); break;
        case 3: recordVisit(); break;
        case 4: listOwners(); break;
        case 5: searchOwnersByName(); break;
        case 6: findPetByMicrochip(); break;
        case 7: listPets(); break;
        case 8: showVisitsInPeriod(); break;
        case 9: showFinancialReport(); break;
        default: return false;
    }
    return true;
}

void Menu::saveChanges() {
    try {
        m_repository.save(m_clinic);
    } catch (const std::exception& error) {
        m_out << "Warning: the change is kept in memory but could not be saved: " << error.what() << "\n";
    }
}

void Menu::registerOwner() {
    m_out << "\n--- Register owner ---\n";
    std::string name = m_input.readText("Name: ");
    std::string phone = m_input.readMatching("Phone (7-15 digits, optional +): ", Owner::isValidPhone,
                                             "Invalid phone number.");
    std::string address = m_input.readText("Address: ");

    int id = m_clinic.addOwner(name, phone, address);
    saveChanges();
    m_out << "Owner registered with id " << id << ".\n";
}

void Menu::registerPet() {
    m_out << "\n--- Register pet ---\n";
    if (m_clinic.getOwners().empty()) {
        m_out << "Register an owner first.\n";
        return;
    }

    int ownerId = m_input.readInt("Owner id: ", 1, m_clinic.getNextOwnerId() - 1);
    const Owner* owner = m_clinic.findOwnerById(ownerId);
    if (owner == nullptr) {
        m_out << "There is no owner with id " << ownerId << ".\n";
        return;
    }
    m_out << "Owner: " << owner->getName() << "\n";

    std::string microchip = m_input.readMatching("Microchip (15 digits): ", Pet::isValidMicrochip,
                                                 "The microchip must be exactly 15 digits.");
    if (m_clinic.microchipExists(microchip)) {
        m_out << "A pet with microchip " << microchip << " is already registered.\n";
        return;
    }
    std::string name = m_input.readText("Pet name: ");
    std::string species = m_input.readText("Species (dog, cat, bird...): ");
    std::string breed = m_input.readOptionalText("Breed (optional): ");
    int age = m_input.readInt("Age in years (0-100): ", 0, 100);

    m_clinic.addPet(ownerId, Pet(name, species, breed, age, microchip, ownerId));
    saveChanges();
    m_out << name << " was registered.\n";
}

void Menu::recordVisit() {
    m_out << "\n--- Record visit ---\n";
    std::string microchip = m_input.readMatching("Pet microchip (15 digits): ", Pet::isValidMicrochip,
                                                 "The microchip must be exactly 15 digits.");
    const Pet* pet = m_clinic.findPetByMicrochip(microchip);
    if (pet == nullptr) {
        m_out << "No pet with microchip " << microchip << " is registered.\n";
        return;
    }
    m_out << "Pet: " << pet->getName() << " (" << pet->getSpecies() << ")\n";

    Date date = m_input.readDate("Visit date (YYYY-MM-DD): ");
    std::string diagnosis = m_input.readText("Diagnosis: ");
    std::string services = m_input.readText("Services performed: ");
    std::string treatment = m_input.readOptionalText("Prescribed treatment (optional): ");
    double price = m_input.readPrice("Price (EUR): ");

    m_clinic.addVisit(microchip, Visit(date, diagnosis, services, price, treatment, microchip));
    saveChanges();
    m_out << "Visit recorded.\n";
}

void Menu::listOwners() {
    m_out << "\n--- All owners ---\n";
    if (m_clinic.getOwners().empty()) {
        m_out << "No owners registered yet.\n";
        return;
    }
    for (const Owner& owner : m_clinic.getOwners()) {
        m_out << owner << "\n";
    }
}

void Menu::searchOwnersByName() {
    m_out << "\n--- Search owners ---\n";
    std::string query = m_input.readText("Name or part of a name: ");
    std::vector<Owner> found = m_clinic.findOwnersByName(query);
    if (found.empty()) {
        m_out << "No owners match \"" << query << "\".\n";
        return;
    }
    m_out << found.size() << " owner(s) found:\n\n";
    for (const Owner& owner : found) {
        m_out << owner << "\n";
    }
}

void Menu::findPetByMicrochip() {
    m_out << "\n--- Find pet ---\n";
    std::string microchip = m_input.readMatching("Microchip (15 digits): ", Pet::isValidMicrochip,
                                                 "The microchip must be exactly 15 digits.");
    const Pet* pet = m_clinic.findPetByMicrochip(microchip);
    if (pet == nullptr) {
        m_out << "No pet with microchip " << microchip << " is registered.\n";
        return;
    }
    m_out << "\n" << *pet;
    const Owner* owner = m_clinic.findOwnerById(pet->getOwnerId());
    if (owner != nullptr) {
        m_out << "Owner: " << owner->getName() << ", " << owner->getPhone() << "\n";
    }
}

void Menu::listPets() {
    m_out << "\n--- All pets ---\n";
    int order = m_input.readInt("Sort by 1) name or 2) age: ", 1, 2);
    std::vector<Pet> pets = order == 1 ? m_clinic.getPetsSortedByName() : m_clinic.getPetsSortedByAge();
    if (pets.empty()) {
        m_out << "No pets registered yet.\n";
        return;
    }
    for (const Pet& pet : pets) {
        m_out << pet.getName() << " | " << pet.getSpecies() << " | age " << pet.getAge() << " | microchip "
              << pet.getMicrochip() << "\n";
    }
}

void Menu::showVisitsInPeriod() {
    m_out << "\n--- Visits in a date range ---\n";
    Date from = m_input.readDate("From (YYYY-MM-DD): ");
    Date to = m_input.readDate("To (YYYY-MM-DD): ");
    std::vector<Visit> visits = m_clinic.visitsBetween(from, to);
    if (visits.empty()) {
        m_out << "No visits between " << from << " and " << to << ".\n";
        return;
    }
    m_out << visits.size() << " visit(s) between " << from << " and " << to << ":\n\n";
    printVisits(visits);
}

void Menu::showFinancialReport() {
    m_out << "\n--- Financial report ---\n";
    int scope = m_input.readInt("Report for 1) all time or 2) a period: ", 1, 2);
    if (scope == 1) {
        m_out << "\n" << FinancialReport(m_clinic.getAllVisits());
        return;
    }
    Date from = m_input.readDate("From (YYYY-MM-DD): ");
    Date to = m_input.readDate("To (YYYY-MM-DD): ");
    m_out << "\n" << FinancialReport(m_clinic.getAllVisits(), from, to);
}

void Menu::printVisits(const std::vector<Visit>& visits) {
    for (const Visit& visit : visits) {
        const Pet* pet = m_clinic.findPetByMicrochip(visit.getPetMicrochip());
        m_out << "Pet:       " << (pet != nullptr ? pet->getName() : "unknown") << " (" << visit.getPetMicrochip()
              << ")\n"
              << visit << "\n";
    }
}
