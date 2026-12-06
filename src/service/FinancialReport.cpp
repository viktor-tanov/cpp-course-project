#include "service/FinancialReport.h"

#include <iomanip>
#include <stdexcept>

FinancialReport::FinancialReport() : m_allTime(true), m_visitCount(0), m_totalRevenue(0.0) {}

FinancialReport::FinancialReport(const std::vector<Visit>& visits) : FinancialReport() {
    for (const Visit& visit : visits) {
        addVisit(visit);
    }
}

FinancialReport::FinancialReport(const std::vector<Visit>& visits, const Date& from, const Date& to)
    : m_allTime(false), m_from(from), m_to(to), m_visitCount(0), m_totalRevenue(0.0) {
    if (to < from) {
        throw std::invalid_argument("The start date must not be after the end date");
    }
    for (const Visit& visit : visits) {
        if (from <= visit.getDate() && visit.getDate() <= to) {
            addVisit(visit);
        }
    }
}

void FinancialReport::addVisit(const Visit& visit) {
    ++m_visitCount;
    m_totalRevenue += visit.getPrice();
}

bool FinancialReport::isAllTime() const { return m_allTime; }
const Date& FinancialReport::getFrom() const { return m_from; }
const Date& FinancialReport::getTo() const { return m_to; }
std::size_t FinancialReport::getVisitCount() const { return m_visitCount; }
double FinancialReport::getTotalRevenue() const { return m_totalRevenue; }

double FinancialReport::getAveragePrice() const {
    if (m_visitCount == 0) {
        return 0.0;
    }
    return m_totalRevenue / static_cast<double>(m_visitCount);
}

std::ostream& operator<<(std::ostream& out, const FinancialReport& report) {
    out << "=== Financial report ===\n"
        << "Period:         ";
    if (report.isAllTime()) {
        out << "all time";
    } else {
        out << report.getFrom() << " to " << report.getTo();
    }
    out << "\n"
        << "Visits:         " << report.getVisitCount() << "\n"
        << std::fixed << std::setprecision(2)
        << "Total revenue:  " << report.getTotalRevenue() << " EUR\n"
        << "Average price:  " << report.getAveragePrice() << " EUR\n";
    return out;
}
