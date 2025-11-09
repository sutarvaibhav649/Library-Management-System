#include "../includes/Database.h"
#include <stdexcept>

Database::Database(const std::string &host, const std::string &user,
                   const std::string &pass, const std::string &db) {
    try {
        driver = get_driver_instance();
        con.reset(driver->connect(host, user, pass));
        con->setSchema(db);
        std::cout << "✅ Connected to MySQL database successfully!\n";
    } catch (sql::SQLException &e) {
        std::cerr << "❌ Database connection failed: " << e.what() << "\n";
        throw;
    }
}

std::unique_ptr<sql::PreparedStatement> Database::prepare(const std::string &query) {
    return std::unique_ptr<sql::PreparedStatement>(con->prepareStatement(query));
}
