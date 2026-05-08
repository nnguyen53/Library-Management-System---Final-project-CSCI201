#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include "Date.h"

class Transaction {
    int patronId;
    std::string patronName;
    std::string bookTitle;
    std::string action;
    Date date;

public:
    Transaction(int pid, const std::string& pname, std::string bt, const std::string& act = "borrowed")
        : patronId(pid), patronName(pname), bookTitle(bt), action(act) {}

    // Construct a Transaction with an explicit date string (used when loading from file)
    Transaction(int pid, const std::string& pname, std::string bt, const std::string& act, const std::string& dateStr)
        : patronId(pid), patronName(pname), bookTitle(bt), action(act), date(dateStr) {}

    void displayTransaction() const {
        std::cout << patronId << "-" << patronName << " " << action << " "
                  << bookTitle << " on "
                  << date.getDate() << std::endl;
    }

    std::string getRecord() const {
        return std::to_string(patronId) + "," + patronName + "," + action + "," + bookTitle + "," + date.getDate();
    }
};

#endif
