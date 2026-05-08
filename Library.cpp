#include "Library.h"
#include "EBook.h"
#include "PrintedBook.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <map>

// implementation of library methods: loading/saving data and handling operations

Library::~Library() {
    for (auto b : books) {
        delete b;
    }
}

void Library::addBook(Book* b) {
    books.push_back(b);
}

void Library::addPatron(const Patron& p) {
    patrons.push_back(p);
}

void Library::displayBooks() const {
    for (auto b : books) {
        b->displayInfo();
    }
}

void Library::displayPatrons() const {
    for (const auto& p : patrons) {
        p.displayPatron();
    }
}

void Library::checkoutBook(int patronId, std::string title) {
    Book* foundBook = nullptr;
    Patron* foundPatron = nullptr;

    for (auto b : books) {
        if (b->getTitle() == title && b->getStatus() == BookStatus::Available) {
            foundBook = b;
            break;
        }
    }

    for (auto& p : patrons) {
        if (p.getId() == patronId) {
            foundPatron = &p;
        }
    }

    if (!foundBook) throw std::runtime_error("Book not available");
    if (!foundPatron) throw std::runtime_error("Invalid patron");

    foundBook->setStatus(BookStatus::CheckedOut);
    foundPatron->borrowBook(foundBook);
    transactions.push_back(Transaction(patronId, foundPatron->getName(), title, "borrowed"));
    
    std::cout << "Book checked out: " << title << std::endl;

    std::cout << "Patron: " 
              << foundPatron->getId()
              << " - "
              << foundPatron->getName()
              << std::endl;

}

void Library::returnBook(int patronId, std::string title) {
    Book* foundBook = nullptr;
    Patron* foundPatron = nullptr;

    for (auto b : books) {
        if (b->getTitle() == title) {
            foundBook = b;
            break;
        }
    }

    for (auto& p : patrons) {
        if (p.getId() == patronId) {
            foundPatron = &p;
            break;
        }
    }

    if (!foundBook) throw std::runtime_error("Book not found");
    if (!foundPatron) throw std::runtime_error("Invalid patron");

    foundBook->setStatus(BookStatus::Available);
    foundPatron->returnBook(foundBook);
    transactions.push_back(Transaction(patronId, foundPatron->getName(), title, "returned"));

    std::cout << "Book returned: " << title << std::endl;
}

void Library::displayTransactions() const {
    for (const auto& t : transactions)
        t.displayTransaction();
}

void Library::searchByAuthor(std::string author) const {
    bool found = false;

    for (auto b : books) {
        if (b->getAuthor().find(author) != std::string::npos) {
            b->displayInfo();
            found = true;
        }
    }

    if (!found)
        std::cout << "No books found for author.\n";
}

void Library::searchByGenre(Genre g) const {
    bool found = false;

    for (auto b : books) {
        if (b->getGenre() == g) {
            b->displayInfo();
            found = true;
        }
    }

    if (!found) {
        std::cout << "No books found in this genre.\n";
    }
}


void Library::loadData() {
    // parse books.txt, patrons.txt, and transactions.txt to populate vectors
    std::ifstream file("books.txt");
    if (!file) throw std::runtime_error("Cannot open file");

    std::string line;
    auto trim = [](std::string &s) {
        while (!s.empty() && isspace((unsigned char)s.front())) s.erase(s.begin());
        while (!s.empty() && isspace((unsigned char)s.back())) s.pop_back();
    };
    while (getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string genre, title, author, type, value;

        getline(ss, genre, ',');
        getline(ss, title, ',');
        getline(ss, author, ',');
        getline(ss, type, ',');
        getline(ss, value, ',');

        trim(genre);
        trim(title);
        trim(author);
        trim(type);
        trim(value);

        try {
            auto parseGenre = [](const std::string& gstr) {
                if (gstr == "Fiction") return Genre::Fiction;
                if (gstr == "Science") return Genre::Science;
                if (gstr == "Fantasy") return Genre::Fantasy;
                if (gstr == "History") return Genre::History;
                if (gstr == "Technology") return Genre::Technology;
                if (gstr == "NonFiction") return Genre::NonFiction;
                if (gstr == "Mystery") return Genre::Mystery;
                if (gstr == "Biography") return Genre::Biography;
                return Genre::Fiction;
            };

            Genre g = parseGenre(genre);

            if (type == "EBook") {
                if (value.empty()) throw std::invalid_argument("empty");
                double size = std::stod(value);
                addBook(new EBook(title, author, g, size));
            } else {
                if (value.empty()) throw std::invalid_argument("empty");
                int pages = std::stoi(value);
                addBook(new PrintedBook(title, author, g, pages));
            }
        }
        catch (const std::invalid_argument& e) {
            throw std::runtime_error(std::string("Invalid numeric value '") + value + "' in line: " + line);
        }
        catch (const std::out_of_range& e) {
            throw std::runtime_error(std::string("Numeric value out of range '") + value + "' in line: " + line);
        }
    }

    // Load patrons
    std::ifstream pfile("patrons.txt");
    if (pfile) {
        while (getline(pfile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string idStr, name;
            getline(ss, idStr, ',');
            getline(ss, name, ',');
            trim(idStr);
            trim(name);
            try {
                int id = std::stoi(idStr);
                addPatron(Patron(name, id));
            } catch (const std::exception& e) {
                throw std::runtime_error(std::string("Invalid patron line: ") + line);
            }
        }
    }

    // Load existing transactions so history is preserved between runs
    std::ifstream tfile("transactions.txt");
    if (tfile) {
        while (getline(tfile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string idStr, name, action, title, dateStr;
            if (!getline(ss, idStr, ',')) continue;
            if (!getline(ss, name, ',')) continue;
            if (!getline(ss, action, ',')) continue;
            if (!getline(ss, title, ',')) continue;
            if (!getline(ss, dateStr)) dateStr = "";
            trim(idStr); trim(name); trim(action); trim(title); trim(dateStr);
            try {
                int id = std::stoi(idStr);
                // Note: Transaction constructor overload (with date) used here
                transactions.push_back(Transaction(id, name, title, action, dateStr));
            } catch (...) {
                // skip malformed lines
                continue;
            }
        }
    }
}

void Library::saveData() {
    // write current book list to output.txt and transactions to transactions.txt
   // std::ofstream file("output.txt");
   // for (auto b : books) {
     //   file << *b << std::endl;
    //}

    std::ofstream tfile("transactions.txt");
    for (const auto& t : transactions) {
        tfile << t.getRecord() << std::endl;
    }
}

static std::string genreToString(Genre g) {
    switch (g) {
    case Genre::Fiction: return "Fiction";
    case Genre::Science: return "Science";
    case Genre::Fantasy: return "Fantasy";
    case Genre::History: return "History";
    case Genre::Technology: return "Technology";
    case Genre::NonFiction: return "NonFiction";
    case Genre::Mystery: return "Mystery";
    case Genre::Biography: return "Biography";
    }
    return "Fiction";
}

void Library::addBookInteractive() {
    std::string line;
    std::cout << "add book - choose type (1=ebook, 2=printed). any other input cancels: ";
    if (!std::getline(std::cin, line)) return;
    int typeChoice = 0;
    try { typeChoice = std::stoi(line); } catch (...) { std::cout << "cancelled: invalid type\n"; return; }
    if (typeChoice != 1 && typeChoice != 2) { std::cout << "Please choose a valid number (1 or 2)\n"; return; }

    std::string title, author;
    std::cout << "enter title: ";
    if (!std::getline(std::cin, title) || title.empty()) { std::cout << "cancelled: empty title\n"; return; }

    std::cout << "enter author: ";
    if (!std::getline(std::cin, author) || author.empty()) { std::cout << "cancelled: empty author\n"; return; }

    std::cout << "choose genre (0=Fiction,1=Science,2=Fantasy,3=History,4=Technology,5=NonFiction,6=Mystery,7=Biography): ";
    if (!std::getline(std::cin, line)) { std::cout << "cancelled\n"; return; }
    int genreInt = -1;
    try { genreInt = std::stoi(line); } catch (...) { std::cout << "cancelled: invalid genre\n"; return; }
    if (genreInt < 0 || genreInt > 7) { std::cout << "cancelled: invalid genre selection\n"; return; }
    Genre g = static_cast<Genre>(genreInt);

    if (typeChoice == 1) {
        std::cout << "enter file size (mb): ";
        if (!std::getline(std::cin, line)) { std::cout << "cancelled\n"; return; }
        double size = 0.0;
        try { size = std::stod(line); } catch (...) { std::cout << "cancelled: invalid size\n"; return; }
        if (size <= 0.0) { std::cout << "cancelled: size must be positive\n"; return; }

        addBook(new EBook(title, author, g, size));
        std::ofstream of("books.txt", std::ios::app);
        of << genreToString(g) << "," << title << "," << author << ",EBook," << size << std::endl;
        std::cout << "ebook added: " << title << std::endl;
    } else {
        std::cout << "enter page count: ";
        if (!std::getline(std::cin, line)) { std::cout << "cancelled\n"; return; }
        int pages = 0;
        try { pages = std::stoi(line); } catch (...) { std::cout << "cancelled: invalid page count\n"; return; }
        if (pages <= 0) { std::cout << "cancelled: page count must be positive\n"; return; }

        addBook(new PrintedBook(title, author, g, pages));
        std::ofstream of("books.txt", std::ios::app);
        of << genreToString(g) << "," << title << "," << author << ",PrintedBook," << pages << std::endl;
        std::cout << "printed book added: " << title << std::endl;
    }
}

void Library::addPatronInteractive() {
    std::string first, last;
    std::cout << "Enter patron first name: ";
    if (!std::getline(std::cin, first) || first.empty()) { std::cout << "cancelled: empty first name\n"; return; }
    if (!first.empty() && first.back() == '\r') first.pop_back();
    // trim whitespace
    while (!first.empty() && isspace((unsigned char)first.front())) first.erase(first.begin());
    while (!first.empty() && isspace((unsigned char)first.back())) first.pop_back();

    std::cout << "Enter patron last name: ";
    if (!std::getline(std::cin, last) || last.empty()) { std::cout << "cancelled: empty last name\n"; return; }
    if (!last.empty() && last.back() == '\r') last.pop_back();
    // trim whitespace
    while (!last.empty() && isspace((unsigned char)last.front())) last.erase(last.begin());
    while (!last.empty() && isspace((unsigned char)last.back())) last.pop_back();

    std::string fullname = first + " " + last;

    // generate next id: max existing id + 1
    int maxId = 0;
    for (const auto& p : patrons) {
        if (p.getId() > maxId) maxId = p.getId();
    }
    int newId = maxId + 1;

    // add to in-memory list
    addPatron(Patron(fullname, newId));

    // ensure file has trailing newline before appending
    bool needNewline = false;
    std::ifstream ifs("patrons.txt", std::ios::binary);
    if (ifs) {
        ifs.seekg(0, std::ios::end);
        std::streampos sz = ifs.tellg();
        if (sz > 0) {
            ifs.seekg(-1, std::ios::end);
            char lastChar = 0;
            ifs.get(lastChar);
            if (lastChar != '\n') needNewline = true;
        }
    }

    std::ofstream of("patrons.txt", std::ios::app);
    if (!of) {
        std::cout << "Failed to open patrons.txt for writing. Patron added in-memory only.\n";
        return;
    }
    if (needNewline) of << std::endl;
    of << newId << "," << fullname << std::endl;

    std::cout << "Patron added: " << newId << " - " << fullname << std::endl;
}
