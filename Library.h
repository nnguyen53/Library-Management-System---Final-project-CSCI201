#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include <map>
#include "Book.h"
#include "Patron.h"
#include "Transaction.h"

// library manages collections of books, patrons, and transactions
// provides operations for checkout, return, search, and persistence

class Library {
    std::vector<Book*> books;
    std::vector<Patron> patrons;
    std::vector<Transaction> transactions;

public:
    ~Library();

    void loadData();
    void saveData();

    void addBook(Book* b);
    void addPatron(const Patron& p);

    // interactively add a patron from user input and persist to patrons.txt
    void addPatronInteractive();

    // interactively add a book from user input and persist to books.txt
    void addBookInteractive();

    void checkoutBook(int patronId, std::string title);
    void returnBook(int patronId, std::string title);

    void displayBooks() const;
    void displayPatrons() const;

    void displayTransactions() const;
    void searchByAuthor(std::string author) const;
    void searchByGenre(Genre g) const;

};

#endif
