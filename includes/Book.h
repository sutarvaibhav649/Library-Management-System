#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>
#include <vector>

class Book {
private:
    int bookId;
    std::string name;
    std::vector<std::string> authors;
    std::string isbn;
    bool isAvailable;

public:
    // Constructors
    Book();
    Book(int bookId, const std::string &name, const std::vector<std::string> &authors,
         const std::string &isbn, bool isAvailable = true);

    // Getters
    int getBookId() const;
    const std::string& getBookName() const;
    const std::vector<std::string>& getBookAuthors() const;
    const std::string& getBookIsbn() const;
    bool getIsAvailable() const;

    // Setters
    void setAvailability(bool status);

    // Utility
    std::string getFormattedAuthors() const;

    // Display
    void displayBook() const;
};

#endif
