#include "../includes/Book.h"
#include <iostream>
#include <algorithm>
#include <sstream> 

// ✅ Default Constructor
Book::Book()
    :bookId(0),name("unknown"),authors(),isbn("N/A"),isAvailable(true) {}

// ✅ parameterized Constructor
Book::Book(int bookId,const std::string &name, const std::vector<std::string> &authors, const std::string &isbn, bool isAvailable)
    :bookId(bookId), name(name), authors(authors), isbn(isbn), isAvailable(isAvailable) {}

// ✅ getter methods
// 🚨 bookId
int Book::getBookId() const {return bookId;}

// 🚨 book name
const std::string& Book::getBookName() const {return name;}

// 🚨 book authors
const std::vector<std::string>& Book ::getBookAuthors() const {return authors;}

// 🚨 book isbn
const std::string& Book::getBookIsbn() const {return isbn;}

// 🚨 book is Available
bool Book::getIsAvailable() const {return isAvailable;}

// ✅ setter method

void Book::setAvailability(bool status){
    isAvailable = status;
}

// ✅ Utility – Format authors into a readable comma-separated string
std::string Book::getFormattedAuthors() const {
    if(authors.empty()) return "unknown";

    std::ostringstream oss;

    for(size_t i = 0; i < authors.size(); ++i){
        oss << authors[i];
        if(i != authors.size() - 1) oss << ", ";;
    }
    return oss.str();
}

// ✅ Display Function – Prints Book details neatly formatted
void Book::displayBook() const {
    std::cout << "---------------------------------------\n";
    std::cout << "📖 Book ID      : " << bookId << "\n";
    std::cout << "📘 Title        : " << name << "\n";
    std::cout << "✍️  Author(s)    : " << getFormattedAuthors() << "\n";
    std::cout << "🔢 ISBN         : " << isbn << "\n";
    std::cout << "📦 Availability : " 
              << (isAvailable ? "Available ✅" : "Issued ❌") 
              << "\n";
    std::cout << "---------------------------------------\n";
}


