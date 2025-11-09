#include "../includes/User.h"

// Default constructor
User::User() : userId(0), userName("Unknown") {}

// Parameterized constructor
User::User(int userId, const std::string &userName)
    : userId(userId), userName(userName) {}

// Getter for user ID
int User::getUserId() const { return userId; }

// Getter for user name
const std::string& User::getUserName() const { return userName; }

// ✅ Getter for issued books
const std::vector<int>& User::getIssuedBooks() const { return issuedBooks; }

// Check if user has a specific book
bool User::hasBook(int bookId) const {
    return std::find(issuedBooks.begin(), issuedBooks.end(), bookId) != issuedBooks.end();
}

// Issue a new book
void User::issueBook(int bookId) {
    if (!hasBook(bookId)) {
        issuedBooks.push_back(bookId);
    } else {
        std::cout << "⚠️  Book ID " << bookId << " is already issued to " << userName << ".\n";
    }
}

// Return a book
void User::returnBook(int bookId) {
    auto it = std::find(issuedBooks.begin(), issuedBooks.end(), bookId);
    if (it != issuedBooks.end()) {
        issuedBooks.erase(it);
    } else {
        std::cout << "⚠️  Book ID " << bookId << " not found in " << userName << "'s issued list.\n";
    }
}

// Display user details
void User::displayUser() const {
    std::cout << "---------------------------------------\n";
    std::cout << "👤 User ID   : " << userId << "\n";
    std::cout << "🧾 Name      : " << userName << "\n";
    std::cout << "📚 Issued Books: ";
    if (issuedBooks.empty()) {
        std::cout << "None";
    } else {
        for (size_t i = 0; i < issuedBooks.size(); ++i) {
            std::cout << issuedBooks[i];
            if (i != issuedBooks.size() - 1) std::cout << ", ";
        }
    }
    std::cout << "\n---------------------------------------\n";
}
