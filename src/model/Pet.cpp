#include "model/Pet.h"

#include <stdexcept>

#include "util/StringUtils.h"

Pet::Pet() : m_age(0), m_ownerId(0) {}

Pet::Pet(const std::string& name, const std::string& species, const std::string& breed,
         int age, const std::string& microchip, int ownerId) {
    setName(name);
    setSpecies(species);
    setBreed(breed);
    setAge(age);
    setMicrochip(microchip);
    setOwnerId(ownerId);
}

const std::string& Pet::getName() const { return m_name; }
const std::string& Pet::getSpecies() const { return m_species; }
const std::string& Pet::getBreed() const { return m_breed; }
int Pet::getAge() const { return m_age; }
const std::string& Pet::getMicrochip() const { return m_microchip; }
int Pet::getOwnerId() const { return m_ownerId; }
const std::vector<Visit>& Pet::getHistory() const { return m_history; }

void Pet::setName(const std::string& name) {
    if (util::trim(name).empty()) {
        throw std::invalid_argument("Pet name must not be empty");
    }
    m_name = name;
}

void Pet::setSpecies(const std::string& species) {
    if (util::trim(species).empty()) {
        throw std::invalid_argument("Species must not be empty");
    }
    m_species = species;
}

void Pet::setBreed(const std::string& breed) {
    m_breed = breed;
}

void Pet::setAge(int age) {
    if (age < 0 || age > 100) {
        throw std::invalid_argument("Age must be between 0 and 100");
    }
    m_age = age;
}

void Pet::setMicrochip(const std::string& microchip) {
    if (!isValidMicrochip(microchip)) {
        throw std::invalid_argument("Microchip must be exactly 15 digits");
    }
    m_microchip = microchip;
}

void Pet::setOwnerId(int ownerId) {
    if (ownerId <= 0) {
        throw std::invalid_argument("Owner id must be positive");
    }
    m_ownerId = ownerId;
}

void Pet::addVisit(const Visit& visit) {
    if (visit.getPetMicrochip() != m_microchip) {
        throw std::invalid_argument("This visit belongs to another pet");
    }
    m_history.push_back(visit);
}

bool Pet::isValidMicrochip(const std::string& microchip) {
    return microchip.size() == 15 && util::isDigits(microchip);
}

bool Pet::operator<(const Pet& other) const {
    std::string myName = util::toLower(m_name);
    std::string otherName = util::toLower(other.m_name);
    if (myName != otherName) {
        return myName < otherName;
    }
    return m_age < other.m_age;
}

std::ostream& operator<<(std::ostream& out, const Pet& pet) {
    out << "=== Pet card ===\n"
        << "Name:      " << pet.getName() << "\n"
        << "Species:   " << pet.getSpecies() << "\n"
        << "Breed:     " << pet.getBreed() << "\n"
        << "Age:       " << pet.getAge() << "\n"
        << "Microchip: " << pet.getMicrochip() << "\n"
        << "Owner id:  " << pet.getOwnerId() << "\n"
        << "--- Medical history (" << pet.getHistory().size() << " visits) ---\n";

    for (const Visit& visit : pet.getHistory()) {
        out << visit << "\n";
    }
    return out;
}
