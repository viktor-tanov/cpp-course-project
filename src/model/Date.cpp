
#include "model/Date.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include<string>

#include "util/StringUtils.h"

Date::Date() : m_day(1), m_month(1), m_year(2000) {}

Date::Date(int day, int month, int year) : Date()
{
    setDate(day, month, year);
}

void Date::setDate(int day, int month, int year)
{
    if (!isValid(day, month, year))
    {
        throw std::invalid_argument("Invalid date");
    }
    m_day = day;
    m_month = month;
    m_year = year;
}

int Date::getDay() const { return m_day; }
int Date::getMonth() const {return m_month;}
int Date::getYear() const {return m_year;}

bool Date::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int Date::daysInMonth(int month, int year) {
    if(month < 1 || month > 12) { return 0; }
    if(month == 2 && isLeapYear(year)) {return 29;}
    const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return days[month - 1];
}

bool Date::isValid(int day, int month, int year) {
    if(year < 1900 || year > 2100) {return false;}
    if(month < 1 || month > 12) { return false; }
    
    return day >= 1 && day <= daysInMonth(month, year);
    
}

Date Date::parse(const std::string& text) {
    const std::string invalidDate = "Date must be in format YYYY-MM-DD";
    if(text.size() != 10 || text[4] != '-' || text[7] != '-') {
        throw std::invalid_argument(invalidDate);
    }

    std::string yearText = text.substr(0, 4);
    std::string monthText = text.substr(5, 2);
    std::string dayText = text.substr(8, 2);

    if(!util::isDigits(yearText) || !util::isDigits(monthText) || !util::isDigits(dayText)) {
        throw std::invalid_argument(invalidDate);
    }

    return Date(std::stoi(dayText), std::stoi(monthText), std::stoi(yearText));
}

std::string Date::toString() const {
    std::ostringstream out;
    out << std::setfill('0')
        << std::setw(4) << m_year << '-'
        << std::setw(2) << m_month << '-'
        << std::setw(2) << m_day;
    return out.str();
}

bool Date::operator<(const Date& other) const {
    if(m_year != other.m_year) {
        return m_year < other.m_year;
    }
    if(m_month != other.m_month) {
        return m_month < other.m_month;
    }

    return m_day < other.m_day;
}

bool Date::operator<=(const Date& other) const {
    return *this < other || *this == other;
}

bool Date::operator==(const Date& other) const {
    return m_day == other.m_day && m_month == other.m_month && m_year == other.m_year;
}

std::ostream& operator<<(std::ostream& out, const Date& date) {
    out << date.toString();
    return out;
}