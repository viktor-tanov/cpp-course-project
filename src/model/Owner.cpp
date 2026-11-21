#include "model/Owner.h"

#include <algorithm>
#include <stdexcept>

#include "util/StringUtils.h"

Owner::Owner() : m_id(0) {}

Owner::Owner(int id, const std::string& name, const std::string& phone, const std::string& address) {
    setId(id);
    setName(name);
    setPhone(phone);
    setAddress(address);
}

int Owner::getId() const { return m_id; }
const std::string& Owner::getName() const { return m_name; }
const std::string& Owner::getPhone() const { return m_phone; }
const std::string& Owner::getAddress() const { return m_address; }
const std::vector<Pet>& Owner::getPets() const { return m_pets; }

void Owner::setId(int id) {
    if (id <= 0) {
        throw std::invalid_argument("Owner id must be positive");
    }
    m_id = id;
}

void Owner::setName(const std::string& name) {
    if (util::trim(name).empty()) {
        throw std::invalid_argument("Owner name must not be empty");
    }
    m_name = name;
}

void Owner::setPhone(const std::string& phone) {
    if (!isValidPhone(phone)) {
        throw std::invalid_argument("Phone must be 7-15 digits, optionally starting with +");
    }
    m_phone = phone;
}

void Owner::setAddress(const std::string& address) {
    if (util::trim(address).empty()) {
        throw std::invalid_argument("Address must not be empty");
    }
    m_address = address;
}

void Owner::addPet(const Pet& pet) {
    if (pet.getOwnerId() != m_id) {
        throw std::invalid_argument("This pet belongs to another owner");
    }
    if (findPet(pet.getMicrochip()) != nullptr) {
        throw std::invalid_argument("This owner already has a pet with that microchip");
    }
    m_pets.push_back(pet);
}

Pet* Owner::findPet(const std::string& microchip) {
    auto it = std::find_if(m_pets.begin(), m_pets.end(),
                           [&microchip](const Pet& pet) { return pet.getMicrochip() == microchip; });
    if (it == m_pets.end()) {
        return nullptr;
    }
    return &(*it);
}

const Pet* Owner::findPet(const std::string& microchip) const {
    auto it = std::find_if(m_pets.begin(), m_pets.end(),
                           [&microchip](const Pet& pet) { return pet.getMicrochip() == microchip; });
    if (it == m_pets.end()) {
        return nullptr;
    }
    return &(*it);
}

bool Owner::isValidPhone(const std::string& phone) {
    std::string digits = phone;
    if (!digits.empty() && digits[0] == '+') {
        digits = digits.substr(1);
    }
    return digits.size() >= 7 && digits.size() <= 15 && util::isDigits(digits);
}

std::ostream& operator<<(std::ostream& out, const Owner& owner) {
    out << "Owner #" << owner.getId() << ": " << owner.getName() << "\n"
        << "Phone:   " << owner.getPhone() << "\n"
        << "Address: " << owner.getAddress() << "\n"
        << "Pets:    ";

    if (owner.getPets().empty()) {
        out << "none";
    }
    for (const Pet& pet : owner.getPets()) {
        out << pet.getName() << " (" << pet.getSpecies() << ")  ";
    }
    out << "\n";
    return out;
}
