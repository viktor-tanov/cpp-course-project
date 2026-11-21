#pragma once
#include <ostream>
#include <string>
#include <vector>

#include "model/Visit.h"


class Pet {
public:
    Pet();
    Pet(const std::string& name, const std::string& species, const std::string& breed,
        int age, const std::string& microchip, int ownerId);  

    const std::string& getName() const;
    const std::string& getSpecies() const;
    const std::string& getBreed() const;
    int getAge() const;
    const std::string& getMicrochip() const;
    int getOwnerId() const;
    const std::vector<Visit>& getHistory() const;

    void setName(const std::string& name);  
    void setSpecies(const std::string& species);  
    void setBreed(const std::string& breed);
    void setAge(int age);  
    void setMicrochip(const std::string& microchip);  
    void setOwnerId(int ownerId);

    void addVisit(const Visit& visit);

    bool operator<(const Pet& other) const;  

    static bool isValidMicrochip(const std::string& microchip);

private:
    std::string m_name;
    std::string m_species;
    std::string m_breed;
    int m_age;
    std::string m_microchip;
    int m_ownerId;
    std::vector<Visit> m_history;
};

std::ostream& operator<<(std::ostream& out, const Pet& pet);  
