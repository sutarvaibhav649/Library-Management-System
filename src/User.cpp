#include "../includes/User.h"
#include <algorithm>

// 🟥 Default constructor
User::User()
    :userId(0), userName("unknown") {}

// 🟥 parameterized constructor
User::User(int userId, const std::string &userName)
    :userId(userId), userName(userName) {}

// ✅ getter method
int User::getUserId() const {return userId;}
const std::string& User::getUserName() const {return userName;}

// 🟥 core functionalities
// check book is already issued
bool User::hasBook(int bookId) const {
    return std::find(issuedBook.begin(),issuedBook.end(),bookId) != issuedBook.end();
}

// ✅ issue a new book
void User::issueBook(int bookId) {
    if (!hasBook(bookId)) {
        issuedBook.push_back(bookId);
    } else {
        std::cout << "⚠️  Book ID " << bookId << " is already issued to " << userName << ".\n";
    }
}

// ✅ Return a book
void User::returnBook(int bookId) {
    auto it = std::find(issuedBook.begin(), issuedBook.end(), bookId);
    if (it != issuedBook.end()) {
        issuedBook.erase(it);
    } else {
        std::cout << "⚠️  Book ID " << bookId << " not found in " << userName << "'s issued list.\n";
    }
}

// ✅ Display user info
void User::displayUser() const {
    std::cout << "---------------------------------------\n";
    std::cout << "👤 User ID   : " << userId << "\n";
    std::cout << "🧾 Name      : " << userName << "\n";
    std::cout << "📚 Issued Books: ";
    if (issuedBook.empty()) {
        std::cout << "None";
    } else {
        for (size_t i = 0; i < issuedBook.size(); ++i) {
            std::cout << issuedBook[i];
            if (i != issuedBook.size() - 1) std::cout << ", ";
        }
    }
    std::cout << "\n---------------------------------------\n";
}