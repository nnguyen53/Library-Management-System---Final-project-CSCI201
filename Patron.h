#ifndef PATRON_H
#define PATRON_H

#include <vector>
#include "Book.h"

// patron represents a library user and tracks borrowed books
class Patron {
    std::string name;
    int id;
    std::vector<Book*> borrowedBooks;

public:
    Patron(std::string n, int i) : name(n), id(i) {}

    int getId() const { return id; }
    std::string getName() const { return name; }

    void borrowBook(Book* b) {
        borrowedBooks.push_back(b);
    }

    void returnBook(Book* b) {
        for (auto it = borrowedBooks.begin(); it != borrowedBooks.end(); ++it) {
            if (*it == b) {
                borrowedBooks.erase(it);
                break;
            }
        }
    }

    void displayPatron() const {
        std::cout << id << " - " << name << std::endl;
    }

    bool operator==(const Patron& other) const {
        return id == other.id;
    }

    friend std::ostream& operator<<(std::ostream& os, const Patron& p) {
        os << p.id << ": " << p.name;
        return os;
    }
};

#endif
