#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>

// genre and bookstatus enums used across project (keep values lowercase in comments)
enum class Genre { Fiction, Science, Fantasy, History, Technology, NonFiction, Mystery, Biography };
enum class BookStatus { Available, CheckedOut };

// book: base class for printed and ebook types
class Book {
protected:
    std::string title;
    std::string author;
    Genre genre;
    BookStatus status;

public:
    Book(std::string t, std::string a, Genre g)
        : title(t), author(a), genre(g), status(BookStatus::Available) {}

    virtual ~Book() {}

    virtual void displayInfo() const {
        std::cout << title << " by " << author << std::endl;
    }

    void setStatus(BookStatus s) { status = s; }
    BookStatus getStatus() const { return status; }

    Genre getGenre() const { return genre; }

    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }

    bool operator==(const Book& other) const {
        return title == other.title;
    }

    friend std::ostream& operator<<(std::ostream& os, const Book& b) {
        os << b.title << " by " << b.author;
        return os;
    }
};

#endif
