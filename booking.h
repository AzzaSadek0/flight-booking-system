#pragma once

#include <string>
#include <vector>
#include "database.h"

struct Booking {
    int booking_id;
    int passenger_id;
    int flight_id;
    std::string seat_no;
    std::string status;
    double payment_amount;
};

class BookingService {
public:
    BookingService(Database& db);

    int reserveSeat(int passenger_id, int flight_id, const std::string& seat_no, double payment);
    bool cancelBooking(int booking_id);
    std::vector<Booking> getBookingsForFlight(int flight_id);
    double getRevenueForFlight(int flight_id);

private:
    Database& db;
};
