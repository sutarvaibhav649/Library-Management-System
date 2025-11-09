#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

class User {
private:
    int userId;
    std::string userName;
    std::vector<int> issuedBooks; // ✅ renamed for clarity

public:
    // ✅ Constructors
    User();
    User(int userId, const std::string &userName);

    // ✅ Getters
    int getUserId() const;
    const std::string& getUserName() const;
    const std::vector<int>& getIssuedBooks() const; // ✅ NEW getter added

    // ✅ Core functionalities
    void issueBook(int bookId);
    void returnBook(int bookId);
    bool hasBook(int bookId) const;

    // ✅ Display
    void displayUser() const;
};

#endif
