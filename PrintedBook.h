#ifndef PRINTEDBOOK_H
#define PRINTEDBOOK_H

#include "Book.h"

class PrintedBook : public Book {
    int pageCount;

public:
    PrintedBook(std::string t, std::string a, Genre g, int pages)
        : Book(t, a, g), pageCount(pages) {}

    void displayInfo() const override {
        std::cout << "[Printed] " << title << " (" << pageCount << " pages)" << std::endl;
    }
};

#endif
