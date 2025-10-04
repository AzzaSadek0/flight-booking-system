#include "flight.h"
#include <sstream>

FlightService::FlightService(Database& db) : db(db) {}

std::vector<Flight> FlightService::searchFlights(const std::string& origin, const std::string& destination, const std::string& date) {
    std::vector<Flight> results;

    std::ostringstream ss;
    ss << "SELECT flight_id, origin, destination, flight_date, flight_time, price, seats_available"
       << " FROM Flights WHERE origin = '" << origin << "' AND destination = '" << destination << "' AND flight_date = '" << date << "'";

    auto rows = db.executeQuery(ss.str());
    for (auto &r : rows) {
        if (r.size() < 7) continue;
        Flight f;
        f.flight_id = std::stoi(r[0]);
        f.origin = r[1];
        f.destination = r[2];
        f.date = r[3];
        f.time = r[4];
        f.price = std::stod(r[5]);
        f.seats_available = std::stoi(r[6]);
        results.push_back(f);
    }

    return results;
}
