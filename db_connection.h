#pragma once

#include <string>
#include "database.h"

// Provides a helper to connect the Database using environment, file, or default placeholder.
namespace DBConnection {
    // Attempt to connect and return true if connected. If connected, db will be ready to use.
    // Resolution order for connection string:
    // 1. FLIGHTDB_CONN environment variable
    // 2. flightdb.conf file in the executable directory (single line with connection string)
    // 3. fallback placeholder
    bool connectWithConfig(Database& db);

    // Helper to read connection string from flightdb.conf if present
    std::string readConnectionStringFromFile(const std::string& path);
}
