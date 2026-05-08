#include <iostream>
#include <string>
#include "Library.h"

using namespace std;

int main() {
    Library library;

    try {
        // load data from books.txt, patrons.txt, and transactions.txt
        library.loadData();
    }
    catch (const std::exception& e) {
        cout << "Error loading data: " << e.what() << endl;
    }

    int choice;

    while (true) {
        cout << "\n===== LIBRARY MENU =====\n";
        cout << "1. Display Books\n";
        cout << "2. Display Patrons\n";
        cout << "3. Checkout Book\n";
        cout << "4. Return Book\n";
        cout << "5. Search By Author\n";
        cout << "6. Search By Genre\n";
        cout << "7. Display Transactions\n";
        cout << "8. Add Book\n";
        cout << "9. Add Patron\n";
        cout << "10. Save & Exit\n";
        cout << "Enter choice: ";

        string inputLine;
        if (!getline(cin, inputLine)) {
            // EOF or input error: save and exit cleanly
            cout << "Input closed. Saving and exiting...\n";
            library.saveData();
            return 0;
        }

        try {
            choice = stoi(inputLine);
        }
        catch (...) {
            cout << "Invalid input. Please enter a number between 1 and 10.\n";
            continue;
        }

        try {
            switch (choice) {

            case 1:
                library.displayBooks();
                break;

            case 2:
                library.displayPatrons();
                break;

            case 3: {
                int patronId;
                string title;

                cout << "Enter Patron ID: ";
                {
                    string idLine;
                    getline(cin, idLine);
                    try {
                        patronId = stoi(idLine);
                    }
                    catch (...) {
                        cout << "Invalid Patron ID. Returning to menu.\n";
                        break;
                    }
                }

                cout << "Enter Book Title: ";
                getline(cin, title);

                library.checkoutBook(patronId, title);
                break;
            }

            case 4: {
                int patronId;
                string title;

                cout << "Enter Patron ID: ";
                {
                    string idLine;
                    getline(cin, idLine);
                    try {
                        patronId = stoi(idLine);
                    }
                    catch (...) {
                        cout << "Invalid Patron ID. Returning to menu.\n";
                        break;
                    }
                }

                cout << "Enter Book Title: ";
                getline(cin, title);

                library.returnBook(patronId, title);
                break;
            }

            case 5: {
                string author;

                cout << "Enter author name: ";
                getline(cin, author);

                library.searchByAuthor(author);
                break;
            }

            case 6: {
                int genre;
                cout << "Enter genre (0=Fiction,1=Science,2=Fantasy,3=History,4=Technology,5=NonFiction,6=Mystery,7=Biography): ";
                {
                    string genreLine;
                    getline(cin, genreLine);
                    try {
                        genre = stoi(genreLine);
                    }
                    catch (...) {
                        cout << "Invalid genre input. Returning to menu.\n";
                        break;
                    }
                }

                if (genre < 0 || genre > 7) {
                    cout << "Invalid genre selection.\n";
                } else {
                    library.searchByGenre(static_cast<Genre>(genre));
                }
                break;
            }

            case 7:
                library.displayTransactions();
                break;

            case 8:
                library.addBookInteractive();
                break;

            case 9:
                library.addPatronInteractive();
                break;

            case 10:
                library.saveData();
                cout << "Data saved. Exiting program...\n";
                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
                break;
            }
        }
        catch (const std::exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}

