#pragma once
#include <ostream>
#include <string>
#include <vector>

#include "model/Pet.h"

class Owner {
public:
    Owner();
    Owner(int id, const std::string& name, const std::string& phone, const std::string& address);

    int getId() const;
    const std::string& getName() const;
    const std::string& getPhone() const;
    const std::string& getAddress() const;
    const std::vector<Pet>& getPets() const;

    void setId(int id);
    void setName(const std::string& name);
    void setPhone(const std::string& phone);
    void setAddress(const std::string& address);

    void addPet(const Pet& pet);
    Pet* findPet(const std::string& microchip);
    const Pet* findPet(const std::string& microchip) const;

    static bool isValidPhone(const std::string& phone);

private:
    int m_id;
    std::string m_name;
    std::string m_phone;
    std::string m_address;
    std::vector<Pet> m_pets;
};

std::ostream& operator<<(std::ostream& out, const Owner& owner);
