#pragma once

#include <string>
#include <vector>
#include "database.h"

struct Flight {
    int flight_id;
    std::string origin;
    std::string destination;
    std::string date; // YYYY-MM-DD
    std::string time; // HH:MM:SS
    double price;
    int seats_available;
};

class FlightService {
public:
    FlightService(Database& db);

    std::vector<Flight> searchFlights(const std::string& origin, const std::string& destination, const std::string& date);

private:
    Database& db;
};
