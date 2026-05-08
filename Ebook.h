#ifndef EBOOK_H
#define EBOOK_H

#include "Book.h"

class EBook : public Book {
    double fileSizeMB;

public:
    EBook(std::string t, std::string a, Genre g, double size)
        : Book(t, a, g), fileSizeMB(size) {}

    void displayInfo() const override {
        std::cout << "[EBook] " << title << " (" << fileSizeMB << " MB)" << std::endl;
    }
};

#endif
