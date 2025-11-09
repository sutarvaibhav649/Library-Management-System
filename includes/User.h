#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
#include <vector>

class User{
    private:
        int userId;
        std::string userName;
        std::vector<int> issuedBook;
    public:
        //🟥 constructors
        User();
        User(int userId, const std::string &userName);

        // ✅ getter methods
        int getUserId () const;
        const std::string& getUserName() const;

        // 🟥 core functionalities
        void issueBook(int bookId);
        void returnBook(int bookId);
        bool hasBook(int bookId) const;

        // Display
        void displayUser() const;
};  

#endif