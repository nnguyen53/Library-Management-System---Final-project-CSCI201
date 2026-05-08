# Library-Management-System---Final-project-CSCI201

This C++ project implements a small-scale **Library Management System** designed to manage books, patrons, and transactions (borrowing and returning). It serves as a practical application of Object-Oriented Programming (OOP) principles, featuring inheritance, polymorphism, and persistent data storage.

## Features
* **Book Management**: Supports different book formats, including Printed Books (tracking page counts) and EBooks (tracking file size in MB).
* **Patron Tracking**: Manages a registry of library users, each identified by a unique ID.
* **Transaction History**: Automatically records every borrow and return action, complete with timestamps generated at the time of the event.
* **Search Capabilities**: Allows users to filter the library collection by Author or Genre (e.g., Fiction, Science, Technology).
* **Data Persistence**: Loads existing data from and saves updates to text files (`books.txt`, `patrons.txt`, and `transactions.txt`), ensuring information is preserved between sessions.
* **Robust Error Handling**: Utilizes C++ exception handling to manage invalid user inputs, missing files, or unavailable books.

## Core Components
The system is built upon a modular class architecture:
* **Book (Base Class)**: Defines core attributes like title, author, and status (Available or CheckedOut).
* **PrintedBook & EBook**: Derived classes that extend the Book class to handle format-specific data.
* **Patron**: Represents the library user and maintains a list of currently borrowed items.
* **Library**: The central controller that manages the collections of books, patrons, and transactions.
* **Transaction**: Records the details of interactions between patrons and books, including the date.
* **Date**: A utility class used to capture and format system time for transaction records.

## Usage
Upon launching the program, users are presented with an interactive console menu:
1.  **Display Books**: Lists all available and checked-out books.
2.  **Display Patrons**: Shows a list of registered library users.
3.  **Checkout Book**: Facilitates borrowing a book by entering a Patron ID and Book Title.
4.  **Return Book**: Processes the return of a borrowed item.
5.  **Search**: Find books by specific authors or genres.
6.  **Add Book/Patron**: Interactive prompts to expand the library's database.
7.  **Save & Exit**: Commits all changes to the data files and closes the program.

## File Requirements
The program expects the following files to be present in the working directory for data persistence:
* `books.txt`: Stores the library's inventory.
* `patrons.txt`: Stores the registered user list.
* `transactions.txt`: Stores the historical record of all borrow/return actions.
