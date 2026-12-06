#include "service/Clinic.h"

#include <algorithm>
#include <stdexcept>

#include "util/StringUtils.h"

Clinic::Clinic() : m_nextOwnerId(1) {}

Clinic::Clinic(const std::vector<Owner>& owners) : m_nextOwnerId(1) {
    for (const Owner& owner : owners) {
        addOwner(owner);
    }
}

const std::vector<Owner>& Clinic::getOwners() const { return m_owners; }
int Clinic::getNextOwnerId() const { return m_nextOwnerId; }

int Clinic::addOwner(const std::string& name, const std::string& phone, const std::string& address) {
    Owner owner(m_nextOwnerId, name, phone, address);
    m_owners.push_back(owner);
    ++m_nextOwnerId;
    return owner.getId();
}

void Clinic::addOwner(const Owner& owner) {
    if (owner.getId() <= 0) {
        throw std::invalid_argument("Owner id must be positive");
    }
    if (findOwnerById(owner.getId()) != nullptr) {
        throw std::invalid_argument("Owner id " + std::to_string(owner.getId()) + " already exists");
    }
    for (const Pet& pet : owner.getPets()) {
        if (microchipExists(pet.getMicrochip())) {
            throw std::invalid_argument("Microchip " + pet.getMicrochip() + " is already registered");
        }
    }
    m_owners.push_back(owner);
    m_nextOwnerId = std::max(m_nextOwnerId, owner.getId() + 1);
}

void Clinic::addPet(int ownerId, const Pet& pet) {
    Owner* owner = findOwnerForUpdate(ownerId);
    if (owner == nullptr) {
        throw std::invalid_argument("No owner with id " + std::to_string(ownerId));
    }
    if (microchipExists(pet.getMicrochip())) {
        throw std::invalid_argument("Microchip " + pet.getMicrochip() + " is already registered");
    }
    owner->addPet(pet);
}

void Clinic::addVisit(const std::string& microchip, const Visit& visit) {
    Pet* pet = findPetForUpdate(microchip);
    if (pet == nullptr) {
        throw std::invalid_argument("No pet with microchip " + microchip);
    }
    pet->addVisit(visit);
}

const Owner* Clinic::findOwnerById(int id) const {
    auto it = std::find_if(m_owners.begin(), m_owners.end(),
                           [id](const Owner& owner) { return owner.getId() == id; });
    if (it == m_owners.end()) {
        return nullptr;
    }
    return &(*it);
}

Owner* Clinic::findOwnerForUpdate(int id) {
    auto it = std::find_if(m_owners.begin(), m_owners.end(),
                           [id](const Owner& owner) { return owner.getId() == id; });
    if (it == m_owners.end()) {
        return nullptr;
    }
    return &(*it);
}

std::vector<Owner> Clinic::findOwnersByName(const std::string& query) const {
    std::string needle = util::toLower(util::trim(query));
    std::vector<Owner> result;
    for (const Owner& owner : m_owners) {
        if (util::toLower(owner.getName()).find(needle) != std::string::npos) {
            result.push_back(owner);
        }
    }
    return result;
}

const Pet* Clinic::findPetByMicrochip(const std::string& microchip) const {
    for (const Owner& owner : m_owners) {
        const Pet* pet = owner.findPet(microchip);
        if (pet != nullptr) {
            return pet;
        }
    }
    return nullptr;
}

Pet* Clinic::findPetForUpdate(const std::string& microchip) {
    for (Owner& owner : m_owners) {
        Pet* pet = owner.findPet(microchip);
        if (pet != nullptr) {
            return pet;
        }
    }
    return nullptr;
}

bool Clinic::microchipExists(const std::string& microchip) const {
    return findPetByMicrochip(microchip) != nullptr;
}

std::vector<Pet> Clinic::getAllPets() const {
    std::vector<Pet> pets;
    for (const Owner& owner : m_owners) {
        pets.insert(pets.end(), owner.getPets().begin(), owner.getPets().end());
    }
    return pets;
}

std::vector<Pet> Clinic::getPetsSortedByName() const {
    std::vector<Pet> pets = getAllPets();
    std::sort(pets.begin(), pets.end());
    return pets;
}

std::vector<Pet> Clinic::getPetsSortedByAge() const {
    std::vector<Pet> pets = getAllPets();
    std::sort(pets.begin(), pets.end(),
              [](const Pet& a, const Pet& b) { return a.getAge() < b.getAge(); });
    return pets;
}

std::vector<Visit> Clinic::getAllVisits() const {
    std::vector<Visit> visits;
    for (const Owner& owner : m_owners) {
        for (const Pet& pet : owner.getPets()) {
            visits.insert(visits.end(), pet.getHistory().begin(), pet.getHistory().end());
        }
    }
    std::sort(visits.begin(), visits.end(),
              [](const Visit& a, const Visit& b) { return a.getDate() < b.getDate(); });
    return visits;
}

std::vector<Visit> Clinic::visitsBetween(const Date& from, const Date& to) const {
    if (to < from) {
        throw std::invalid_argument("The start date must not be after the end date");
    }
    std::vector<Visit> result;
    for (const Visit& visit : getAllVisits()) {
        if (from <= visit.getDate() && visit.getDate() <= to) {
            result.push_back(visit);
        }
    }
    return result;
}
