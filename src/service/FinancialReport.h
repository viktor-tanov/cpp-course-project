#pragma once
#include <cstddef>
#include <ostream>
#include <vector>

#include "model/Date.h"
#include "model/Visit.h"

class FinancialReport {
public:
    FinancialReport();
    explicit FinancialReport(const std::vector<Visit>& visits);
    FinancialReport(const std::vector<Visit>& visits, const Date& from, const Date& to);

    bool isAllTime() const;
    const Date& getFrom() const;
    const Date& getTo() const;
    std::size_t getVisitCount() const;
    double getTotalRevenue() const;
    double getAveragePrice() const;

private:
    void addVisit(const Visit& visit);

    bool m_allTime;
    Date m_from;
    Date m_to;
    std::size_t m_visitCount;
    double m_totalRevenue;
};

std::ostream& operator<<(std::ostream& out, const FinancialReport& report);
