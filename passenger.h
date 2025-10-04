#pragma once

#include <string>
#include "database.h"

struct Passenger {
    int passenger_id;
    std::string name;
    std::string email;
    std::string phone;
};

class PassengerService {
public:
    PassengerService(Database& db);

    int createPassenger(const Passenger& p); // returns passenger_id or -1 on error
    Passenger getPassenger(int passenger_id);

private:
    Database& db;
};
