#include "model/Visit.h"

#include <cmath>
#include <iomanip>
#include <stdexcept>

#include "util/StringUtils.h"

Visit::Visit() : m_price(0.0) {}

Visit::Visit(const Date& date, const std::string& diagnosis, const std::string& services,
             double price, const std::string& treatment, const std::string& petMicrochip) {
    setDate(date);
    setDiagnosis(diagnosis);
    setServices(services);
    setPrice(price);
    setTreatment(treatment);
    setPetMicrochip(petMicrochip);
}

const Date& Visit::getDate() const { return m_date; }
const std::string& Visit::getDiagnosis() const { return m_diagnosis; }
const std::string& Visit::getServices() const { return m_services; }
double Visit::getPrice() const { return m_price; }
const std::string& Visit::getTreatment() const { return m_treatment; }
const std::string& Visit::getPetMicrochip() const { return m_petMicrochip; }

void Visit::setDate(const Date& date) {
    m_date = date;
}

void Visit::setDiagnosis(const std::string& diagnosis) {
    if (util::trim(diagnosis).empty()) {
        throw std::invalid_argument("Diagnosis must not be empty");
    }
    m_diagnosis = diagnosis;
}

void Visit::setServices(const std::string& services) {
    if (util::trim(services).empty()) {
        throw std::invalid_argument("Services must not be empty");
    }
    m_services = services;
}

void Visit::setPrice(double price) {
    if (!std::isfinite(price) || price <= 0) {
        throw std::invalid_argument("Price must be a positive number");
    }
    m_price = price;
}

void Visit::setTreatment(const std::string& treatment) {
    m_treatment = treatment;
}

void Visit::setPetMicrochip(const std::string& petMicrochip) {
    m_petMicrochip = petMicrochip;
}

std::ostream& operator<<(std::ostream& out, const Visit& visit) {
    out << "Date:      " << visit.getDate() << "\n"
        << "Diagnosis: " << visit.getDiagnosis() << "\n"
        << "Services:  " << visit.getServices() << "\n"
        << "Treatment: " << visit.getTreatment() << "\n"
        << "Price:     " << std::fixed << std::setprecision(2) << visit.getPrice() << " EUR\n";
    return out;
}
