#ifndef DATABASE_H
#define DATABASE_H

#include <cppconn/driver.h>
#include <cppconn/connection.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/prepared_statement.h>
#include <iostream>

class Database {
private:
    sql::Driver *driver;
    std::unique_ptr<sql::Connection> con;

public:
    Database(const std::string &host, const std::string &user,
             const std::string &pass, const std::string &db);

    std::unique_ptr<sql::PreparedStatement> prepare(const std::string &query);
};

#endif
