#include "db_connection.h"
#include <cstdlib>
#include <fstream>
#include <iostream>

namespace DBConnection {

std::string readConnectionStringFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) return std::string();
    std::string line;
    std::getline(in, line);
    return line;
}

bool connectWithConfig(Database& db) {
    // 1: environment variable
    const char* env = std::getenv("FLIGHTDB_CONN");
    std::string conn;
    if (env) conn = env;

    // 2: config file flightdb.conf in current directory
    if (conn.empty()) {
        conn = readConnectionStringFromFile("flightdb.conf");
    }

    // 3: fallback placeholder
    if (conn.empty()) {
         conn = "Driver={ODBC Driver 18 for SQL Server};Server=AZZZA-SADEK;Database=FlightBookingDB;Trusted_Connection=yes;Encrypt=yes;TrustServerCertificate=yes;";
         std::cout << "Using fallback connection string placeholder. Create flightdb.conf or set FLIGHTDB_CONN for persistent config.\n";
       }

    bool ok = db.connect(conn);
    if (!ok) {
        std::cerr << "DB connection failed. Check flightdb.conf or FLIGHTDB_CONN." << std::endl;
    }
    return ok;
}

} // namespace DBConnection
