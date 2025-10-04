#include "passenger.h"
#include <sstream>
#include <iostream>

PassengerService::PassengerService(Database& db) : db(db) {}

int PassengerService::createPassenger(const Passenger& p) {
    std::ostringstream ss;
    ss << "SET NOCOUNT ON; INSERT INTO Passengers (name, email, phone) VALUES ('"
       << Database::escapeSqlString(p.name) << "', '" 
       << Database::escapeSqlString(p.email) << "', '" 
       << Database::escapeSqlString(p.phone) << "'); SELECT CAST(SCOPE_IDENTITY() AS INT);";

    auto rows = db.executeQuery(ss.str());
    if (!rows.empty() && !rows[0].empty()) {
        try {
            return std::stoi(rows[0][0]);
        } catch (...) {
            std::cerr << "Failed to parse IDENTITY value\n";
            return -1;
        }
    }
    std::cerr << "No IDENTITY value returned\n";
    return -1;
}

Passenger PassengerService::getPassenger(int passenger_id) {
    Passenger p{};
    std::ostringstream ss;
    ss << "SELECT passenger_id, name, email, phone FROM Passengers WHERE passenger_id = " << passenger_id;
    auto rows = db.executeQuery(ss.str());
    if (!rows.empty()) {
        auto &r = rows[0];
        if (r.size() >= 4) {
            p.passenger_id = std::stoi(r[0]);
            p.name = r[1];
            p.email = r[2];
            p.phone = r[3];
        }
    }
    return p;
}
