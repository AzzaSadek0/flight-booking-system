#pragma once

#include <string>
#include <vector>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <sqlext.h>
#include <sql.h>

// Simple ODBC helper for SQL Server. Update the connection string to match your environment.
class Database {
public:
    Database();
    ~Database();

    // Connect using a full connection string (recommended) or DSN
    bool connect(const std::string& connectionString);
    void disconnect();

    // SQL injection protection
    static std::string escapeSqlString(const std::string& str) {
        std::string escaped;
        escaped.reserve(str.length() * 2);
        for (char c : str) {
            if (c == '\'') escaped += "''";  // Double single quotes for SQL Server
            else escaped += c;
        }
        return escaped;
    }

    // Execute a non-query (INSERT/UPDATE/DELETE)
    bool executeNonQuery(const std::string& sql);

    // Execute a query and return results as vector of vector of strings
    std::vector<std::vector<std::string>> executeQuery(const std::string& sql);

private:
    SQLHENV hEnv = SQL_NULL_HENV;
    SQLHDBC hDbc = SQL_NULL_HDBC;
    bool connected = false;
};

// Example connection string for SQL Server (replace values):
// "Driver={ODBC Driver 17 for SQL Server};Server=SERVER_NAME;Database=FlightBookingDB;UID=sa;PWD=your_password;Encrypt=no;"
