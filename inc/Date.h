#ifndef DATE_H
#define DATE_H

#include <string>
#include <sstream>
#include <iostream>
#include <iomanip>

struct Date  
{
    int day;
    int month;
    int year;

    Date(int d = 1, int m = 1, int y = 2000);

    std::string toString() const;

    // Overload < operator for comparison
    bool operator<(const Date& other) const {
        if (year != other.year) return year < other.year;
        if (month != other.month) return month < other.month;
        return day < other.day;
    }
};

// Overload << operator for easy output
inline std::ostream& operator<<(std::ostream& os, const Date& date) {
    os << (date.day < 10 ? "0" : "") << date.day << "-"
       << (date.month < 10 ? "0" : "") << date.month << "-"
       << date.year;
    return os;
}

typedef struct Date DateType;

#endif

