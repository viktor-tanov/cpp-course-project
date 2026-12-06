#pragma once
#include <string>
#include <vector>

#include "model/Owner.h"

class Clinic {
public:
    Clinic();
    explicit Clinic(const std::vector<Owner>& owners);

    const std::vector<Owner>& getOwners() const;
    int getNextOwnerId() const;

    int addOwner(const std::string& name, const std::string& phone, const std::string& address);
    void addOwner(const Owner& owner);
    void addPet(int ownerId, const Pet& pet);
    void addVisit(const std::string& microchip, const Visit& visit);

    const Owner* findOwnerById(int id) const;
    std::vector<Owner> findOwnersByName(const std::string& query) const;
    const Pet* findPetByMicrochip(const std::string& microchip) const;
    bool microchipExists(const std::string& microchip) const;

    std::vector<Pet> getPetsSortedByName() const;
    std::vector<Pet> getPetsSortedByAge() const;
    std::vector<Visit> getAllVisits() const;
    std::vector<Visit> visitsBetween(const Date& from, const Date& to) const;

private:
    Owner* findOwnerForUpdate(int id);
    Pet* findPetForUpdate(const std::string& microchip);
    std::vector<Pet> getAllPets() const;

    std::vector<Owner> m_owners;
    int m_nextOwnerId;
};
