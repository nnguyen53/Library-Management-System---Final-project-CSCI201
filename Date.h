#ifndef DATE_H
#define DATE_H

#include <iostream>
#include <ctime>

class Date {
    std::string dateStr;

public:
    Date() {
        time_t now = time(0);
        dateStr = ctime(&now);
        if (!dateStr.empty() && dateStr.back() == '\n')
            dateStr.pop_back();
    }

    // Construct a Date from a saved date string (used when loading transactions)
    Date(const std::string& s) : dateStr(s) {}

    std::string getDate() const {
        return dateStr;
    }
};

#endif
