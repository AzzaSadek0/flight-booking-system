#include <iostream>
#include "database.h"
#include "db_connection.h"

int main() {
    std::cout << "Testing database connection..." << std::endl;
    
    Database db;
    if (!DBConnection::connectWithConfig(db)) {
        std::cerr << "Connection test failed - could not establish database connection" << std::endl;
        return 1;
    }

    std::cout << "Connection successful, testing query..." << std::endl;

    // Test query with error handling
    try {
        auto rows = db.executeQuery("SELECT TOP 1 flight_id, origin, destination, flight_date, flight_time, price, seats_available FROM Flights");
        if (rows.empty()) {
            std::cout << "Connected successfully but no flights found in database (table may be empty)." << std::endl;
        } else {
            std::cout << "Test query successful. First flight:\n";
            for (const auto& row : rows) {
                std::cout << "Flight ID: " << row[0] << "\n"
                         << "Route: " << row[1] << " -> " << row[2] << "\n"
                         << "Date/Time: " << row[3] << " " << row[4] << "\n"
                         << "Price: $" << row[5] << "\n"
                         << "Available Seats: " << row[6] << std::endl;
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error executing test query: " << e.what() << std::endl;
        return 1;
    }

    std::cout << "\nRunning schema validation..." << std::endl;
    
    // Verify database schema
    try {
        auto tables = db.executeQuery(
            "SELECT TABLE_NAME FROM INFORMATION_SCHEMA.TABLES "
            "WHERE TABLE_TYPE = 'BASE TABLE' AND TABLE_NAME IN ('Flights', 'Passengers', 'Bookings')"
        );
        
        std::cout << "Found " << tables.size() << " of 3 required tables:" << std::endl;
        for (const auto& row : tables) {
            std::cout << "- " << row[0] << std::endl;
        }
        
        if (tables.size() < 3) {
            std::cout << "Warning: Some required tables are missing. Run schema.sql to create the database structure." << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error checking schema: " << e.what() << std::endl;
    }

    db.disconnect();
    std::cout << "\nTest complete. Database connection working correctly." << std::endl;
    return 0;
}
