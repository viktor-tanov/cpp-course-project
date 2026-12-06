#pragma once
#include <ostream>
#include <vector>

#include "persistence/ClinicRepository.h"
#include "service/Clinic.h"
#include "ui/ConsoleInput.h"

class Menu {
public:
    Menu(Clinic& clinic, const ClinicRepository& repository, ConsoleInput& input);
    Menu(Clinic& clinic, const ClinicRepository& repository, ConsoleInput& input, std::ostream& out);

    void run();

private:
    void printMainMenu();
    bool handleChoice(int choice);
    void saveChanges();

    void registerOwner();
    void registerPet();
    void recordVisit();
    void listOwners();
    void searchOwnersByName();
    void findPetByMicrochip();
    void listPets();
    void showVisitsInPeriod();
    void showFinancialReport();

    void printVisits(const std::vector<Visit>& visits);

    Clinic& m_clinic;
    const ClinicRepository& m_repository;
    ConsoleInput& m_input;
    std::ostream& m_out;
};
