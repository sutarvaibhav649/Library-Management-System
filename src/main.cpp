#include "../includes/Library.h"
#include "../includes/Database.h"
#include <iostream>
#include <limits>
#include <cstdlib> // for getenv

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    // ==============================
    //  Database Connection
    // ==============================
    std::string host = "tcp://" + std::string(std::getenv("DB_HOST")) + ":3306";
    std::string user = std::getenv("DB_USER");
    std::string pass = std::getenv("DB_PASS");
    std::string dbName = std::getenv("DB_NAME");

    try {
        Database dbConn(host, user, pass, dbName);
        Library lib;

        int choice;
        do {
            std::cout << "\n=============================\n";
            std::cout << "📚 Library Management System (MySQL)\n";
            std::cout << "=============================\n";
            std::cout << "1. Add Book\n";
            std::cout << "2. Add User\n";
            std::cout << "3. Issue Book\n";
            std::cout << "4. Return Book\n";
            std::cout << "5. Search Book\n";
            std::cout << "6. Display All Books\n";
            std::cout << "7. Display All Users\n";
            std::cout << "8. Exit\n";
            std::cout << "-----------------------------\n";
            std::cout << "Enter your choice: ";
            std::cin >> choice;

            if (std::cin.fail()) {
                clearInput();
                std::cout << "❌ Invalid input! Please enter a number.\n";
                continue;
            }

            switch (choice) {
                // ----------------------------
                case 1: {
                    int id;
                    std::string title, author, isbn;
                    std::cout << "Enter Book ID: "; std::cin >> id; clearInput();
                    std::cout << "Enter Title: "; std::getline(std::cin, title);
                    std::cout << "Enter Author: "; std::getline(std::cin, author);
                    std::cout << "Enter ISBN: "; std::getline(std::cin, isbn);

                    Book b(id, title, {author}, isbn, true);
                    lib.addBook(b, dbConn);
                    break;
                }

                // ----------------------------
                case 2: {
                    int id;
                    std::string name;
                    std::cout << "Enter User ID: "; std::cin >> id; clearInput();
                    std::cout << "Enter User Name: "; std::getline(std::cin, name);

                    User u(id, name);
                    lib.addUser(u, dbConn);
                    break;
                }

                // ----------------------------
                case 3: {
                    int uid, bid;
                    std::cout << "Enter User ID: "; std::cin >> uid;
                    std::cout << "Enter Book ID: "; std::cin >> bid;
                    lib.issueBook(uid, bid, dbConn);
                    break;
                }

                // ----------------------------
                case 4: {
                    int uid, bid;
                    std::cout << "Enter User ID: "; std::cin >> uid;
                    std::cout << "Enter Book ID: "; std::cin >> bid;
                    lib.returnBook(uid, bid, dbConn);
                    break;
                }

                // ----------------------------
                case 5: {
                    std::string keyword;
                    std::cout << "Enter search keyword: ";
                    clearInput();
                    std::getline(std::cin, keyword);
                    lib.searchBook(keyword, dbConn);
                    break;
                }

                // ----------------------------
                case 6:
                    lib.displayAllBooks(dbConn);
                    break;

                // ----------------------------
                case 7:
                    lib.displayAllUsers(dbConn);
                    break;

                // ----------------------------
                case 8:
                    std::cout << "👋 Exiting system. Goodbye!\n";
                    break;

                default:
                    std::cout << "⚠️  Invalid choice! Try again.\n";
                    break;
            }

        } while (choice != 8);

    } catch (sql::SQLException &e) {
        std::cerr << "❌ Database connection error: " << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "❌ Unexpected error occurred.\n";
        return 1;
    }

    return 0;
}
