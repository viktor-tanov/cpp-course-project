#pragma once
#include <ostream>
#include <string>

#include "model/Date.h"

class Visit {
public:
    Visit();
    Visit(const Date& date, const std::string& diagnosis, const std::string& services,
          double price, const std::string& treatment, const std::string& petMicrochip);

    const Date& getDate() const;
    const std::string& getDiagnosis() const;
    const std::string& getServices() const;
    double getPrice() const;
    const std::string& getTreatment() const;
    const std::string& getPetMicrochip() const;

    void setDate(const Date& date);
    void setDiagnosis(const std::string& diagnosis);
    void setServices(const std::string& services);
    void setPrice(double price);
    void setTreatment(const std::string& treatment);
    void setPetMicrochip(const std::string& petMicrochip);

private:
    Date m_date;
    std::string m_diagnosis;
    std::string m_services;
    double m_price;
    std::string m_treatment;
    std::string m_petMicrochip;
};

std::ostream& operator<<(std::ostream& out, const Visit& visit);
