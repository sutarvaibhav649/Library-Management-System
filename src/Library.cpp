#include "../includes/Library.h"
#include "../includes/Database.h"
#include <iostream>
#include <algorithm>
#include <stdexcept>

// ======================================================
//  Add Book
// ======================================================
void Library::addBook(const Book &book, Database &db) {
    try {
        auto stmt = db.prepare("INSERT INTO books (book_id, title, author, isbn, available) VALUES (?, ?, ?, ?, ?)");
        stmt->setInt(1, book.getBookId());
        stmt->setString(2, book.getBookName());
        stmt->setString(3, book.getFormattedAuthors());
        stmt->setString(4, book.getBookIsbn());
        stmt->setBoolean(5, book.getIsAvailable());
        stmt->execute();
        std::cout << "✅ Book added successfully to database!\n";
    } catch (sql::SQLException &e) {
        std::cerr << "❌ Failed to add book: " << e.what() << "\n";
    }
}

// ======================================================
//  Add User
// ======================================================
void Library::addUser(const User &user, Database &db) {
    try {
        auto stmt = db.prepare("INSERT INTO users (user_id, name) VALUES (?, ?)");
        stmt->setInt(1, user.getUserId());
        stmt->setString(2, user.getUserName());
        stmt->execute();
        std::cout << "✅ User added successfully to database!\n";
    } catch (sql::SQLException &e) {
        std::cerr << "❌ Failed to add user: " << e.what() << "\n";
    }
}

// ======================================================
//  Delete Book
// ======================================================
void Library::deleteBook(int bookId, Database &db) {
    try {
        auto stmt = db.prepare("DELETE FROM books WHERE book_id = ?");
        stmt->setInt(1, bookId);
        stmt->execute();
        std::cout << "🗑️  Book deleted successfully!\n";
    } catch (sql::SQLException &e) {
        std::cerr << "❌ Failed to delete book: " << e.what() << "\n";
    }
}

// ======================================================
//  Delete User
// ======================================================
void Library::deleteUser(int userId, Database &db) {
    try {
        auto stmt = db.prepare("DELETE FROM users WHERE user_id = ?");
        stmt->setInt(1, userId);
        stmt->execute();
        std::cout << "🗑️  User deleted successfully!\n";
    } catch (sql::SQLException &e) {
        std::cerr << "❌ Failed to delete user: " << e.what() << "\n";
    }
}

// ======================================================
//  Issue Book
// ======================================================
void Library::issueBook(int userId, int bookId, Database &db) {
    try {
        auto checkBook = db.prepare("SELECT available FROM books WHERE book_id = ?");
        checkBook->setInt(1, bookId);
        std::unique_ptr<sql::ResultSet> res(checkBook->executeQuery());

        if (!res->next()) {
            std::cout << "❌ Book ID not found.\n";
            return;
        }
        bool available = res->getBoolean("available");

        if (!available) {
            std::cout << "⚠️  Book already issued.\n";
            return;
        }

        // Insert issue record
        auto issueStmt = db.prepare("INSERT INTO issued_books (user_id, book_id) VALUES (?, ?)");
        issueStmt->setInt(1, userId);
        issueStmt->setInt(2, bookId);
        issueStmt->execute();

        // Update book availability
        auto updateStmt = db.prepare("UPDATE books SET available = FALSE WHERE book_id = ?");
        updateStmt->setInt(1, bookId);
        updateStmt->execute();

        std::cout << "✅ Book issued successfully!\n";
    } catch (sql::SQLException &e) {
        std::cerr << "❌ Issue operation failed: " << e.what() << "\n";
    }
}

// ======================================================
//  Return Book
// ======================================================
void Library::returnBook(int userId, int bookId, Database &db) {
    try {
        // Delete from issued_books
        auto delStmt = db.prepare("DELETE FROM issued_books WHERE user_id = ? AND book_id = ?");
        delStmt->setInt(1, userId);
        delStmt->setInt(2, bookId);
        int affected = delStmt->executeUpdate();

        if (affected == 0) {
            std::cout << "⚠️  No such issue record found.\n";
            return;
        }

        // Mark book available
        auto updateStmt = db.prepare("UPDATE books SET available = TRUE WHERE book_id = ?");
        updateStmt->setInt(1, bookId);
        updateStmt->execute();

        std::cout << "✅ Book returned successfully!\n";
    } catch (sql::SQLException &e) {
        std::cerr << "❌ Return operation failed: " << e.what() << "\n";
    }
}

// ======================================================
//  Display All Books
// ======================================================
void Library::displayAllBooks(Database &db) {
    try {
        auto stmt = db.prepare("SELECT * FROM books");
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery());

        std::cout << "\n=== Library Books ===\n";
        while (res->next()) {
            std::cout << "---------------------------------------\n";
            std::cout << "📖 Book ID      : " << res->getInt("book_id") << "\n";
            std::cout << "📘 Title        : " << res->getString("title") << "\n";
            std::cout << "✍️  Author(s)    : " << res->getString("author") << "\n";
            std::cout << "🔢 ISBN         : " << res->getString("isbn") << "\n";
            std::cout << "📦 Availability : "
                      << (res->getBoolean("available") ? "Available ✅" : "Issued ❌") << "\n";
        }
    } catch (sql::SQLException &e) {
        std::cerr << "❌ Failed to retrieve books: " << e.what() << "\n";
    }
}

// ======================================================
//  Display All Users
// ======================================================
void Library::displayAllUsers(Database &db) {
    try {
        auto stmt = db.prepare("SELECT * FROM users");
        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery());

        std::cout << "\n=== Library Users ===\n";
        while (res->next()) {
            int userId = res->getInt("user_id");
            std::cout << "---------------------------------------\n";
            std::cout << "👤 User ID   : " << userId << "\n";
            std::cout << "🧾 Name      : " << res->getString("name") << "\n";

            // Fetch issued books
            auto issueStmt = db.prepare("SELECT book_id FROM issued_books WHERE user_id = ?");
            issueStmt->setInt(1, userId);
            std::unique_ptr<sql::ResultSet> issued(issueStmt->executeQuery());

            std::cout << "📚 Issued Books: ";
            bool hasAny = false;
            while (issued->next()) {
                hasAny = true;
                std::cout << issued->getInt("book_id") << " ";
            }
            if (!hasAny) std::cout << "None";
            std::cout << "\n";
        }
    } catch (sql::SQLException &e) {
        std::cerr << "❌ Failed to retrieve users: " << e.what() << "\n";
    }
}

// ======================================================
//  Search Book by Title / Author / ISBN
// ======================================================
void Library::searchBook(const std::string &keyword, Database &db) {
    try {
        auto stmt = db.prepare(
            "SELECT * FROM books WHERE title LIKE ? OR author LIKE ? OR isbn LIKE ?");
        std::string pattern = "%" + keyword + "%";
        stmt->setString(1, pattern);
        stmt->setString(2, pattern);
        stmt->setString(3, pattern);

        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery());
        bool found = false;
        while (res->next()) {
            found = true;
            std::cout << "---------------------------------------\n";
            std::cout << "📖 Book ID      : " << res->getInt("book_id") << "\n";
            std::cout << "📘 Title        : " << res->getString("title") << "\n";
            std::cout << "✍️  Author(s)    : " << res->getString("author") << "\n";
            std::cout << "🔢 ISBN         : " << res->getString("isbn") << "\n";
            std::cout << "📦 Availability : "
                      << (res->getBoolean("available") ? "Available ✅" : "Issued ❌") << "\n";
        }
        if (!found)
            std::cout << "⚠️  No matching books found.\n";
    } catch (sql::SQLException &e) {
        std::cerr << "❌ Search failed: " << e.what() << "\n";
    }
}
