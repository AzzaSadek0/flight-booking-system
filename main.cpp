#include <iostream>
#include "database.h"
#include "flight.h"
#include "passenger.h"
#include "booking.h"
#include "db_connection.h"

int main(int /*argc*/, char** /*argv*/) {
    Database db;
    if (!DBConnection::connectWithConfig(db)) {
        return 1;
    }

    FlightService flightSvc(db);
    PassengerService passengerSvc(db);
    BookingService bookingSvc(db);

    // Example flow: search flights
    auto flights = flightSvc.searchFlights("New York", "Los Angeles", "2025-10-15");
    std::cout << "Found " << flights.size() << " flights:\n";
    for (auto &f : flights) {
        std::cout << f.flight_id << ": " << f.origin << " -> " << f.destination << " date:" << f.date << " time:" << f.time << " price:" << f.price << " seats:" << f.seats_available << "\n";
    }

    // Create a passenger
    Passenger p;
    p.name = "John Doe";
    p.email = "john@example.com";
    p.phone = "555-0100";
    int pid = passengerSvc.createPassenger(p);
    std::cout << "Created passenger id: " << pid << "\n";

    if (!flights.empty() && pid > 0) {
        int bookingId = bookingSvc.reserveSeat(pid, flights[0].flight_id, "12A", flights[0].price);
        std::cout << "Booking result id: " << bookingId << "\n";
    }

    db.disconnect();
    return 0;
}
