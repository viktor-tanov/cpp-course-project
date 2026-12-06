#pragma once
#include <ostream>
#include <string>

class Date {
    public:
        Date();
        Date(int day, int month, int year);

        int getDay() const;
        int getMonth() const;
        int getYear() const;

        void setDate(int day, int month, int year);

        std::string toString() const;

        bool operator<(const Date& other) const;
        bool operator<=(const Date& other) const;
        bool operator==(const Date& other) const;

        static bool isLeapYear(int year);
        static int daysInMonth(int month, int year);
        static bool isValid(int day, int month, int year);
        static Date parse(const std::string& text);

    private: 
        int m_day;
        int m_month;
        int m_year;
};

std::ostream& operator<<(std::ostream& out, const Date& date);