#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "User.h"
#include "Database.h"
#include <vector>

class Library {
public:
    // CRUD Operations
    void addBook(const Book &book, Database &db);
    void addUser(const User &user, Database &db);
    void deleteBook(int bookId, Database &db);
    void deleteUser(int userId, Database &db);

    // Book/User Operations
    void issueBook(int userId, int bookId, Database &db);
    void returnBook(int userId, int bookId, Database &db);

    // Display
    void displayAllBooks(Database &db);
    void displayAllUsers(Database &db);

    // Search
    void searchBook(const std::string &keyword, Database &db);
};

#endif
