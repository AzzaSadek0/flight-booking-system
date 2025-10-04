#include "booking.h"
#include <sstream>

BookingService::BookingService(Database& db) : db(db) {}

int BookingService::reserveSeat(int passenger_id, int flight_id, const std::string& seat_no, double payment) {
    // Basic flow: insert booking, decrement seats_available
    std::ostringstream ss;
    ss << "SET TRANSACTION ISOLATION LEVEL SERIALIZABLE; ";
    ss << "BEGIN TRANSACTION; ";
    ss << "IF NOT EXISTS (SELECT 1 FROM Passengers WHERE passenger_id = " << passenger_id << ") BEGIN ROLLBACK; SELECT -2; END; ";
    ss << "IF NOT EXISTS (SELECT 1 FROM Flights WHERE flight_id = " << flight_id << " AND seats_available > 0) BEGIN ROLLBACK; SELECT -3; END; ";
    ss << "INSERT INTO Bookings (passenger_id, flight_id, seat_no, status, payment_amount) VALUES ("
       << passenger_id << ", " << flight_id << ", '" << Database::escapeSqlString(seat_no) << "', 'RESERVED', " << payment << "); ";
    ss << "UPDATE Flights WITH (ROWLOCK) SET seats_available = seats_available - 1 WHERE flight_id = " << flight_id << " AND seats_available > 0; ";
    ss << "IF @@ROWCOUNT = 0 BEGIN ROLLBACK; SELECT -1; END ELSE BEGIN COMMIT; SELECT CAST(SCOPE_IDENTITY() AS INT); END";

    auto rows = db.executeQuery(ss.str());
    if (!rows.empty() && !rows[0].empty()) {
        try { return std::stoi(rows[0][0]); } catch (...) { return -1; }
    }
    return -1;
}

bool BookingService::cancelBooking(int booking_id) {
    std::ostringstream ss;
    ss << "BEGIN TRANSACTION; ";
    ss << "UPDATE Bookings SET status = 'CANCELLED' WHERE booking_id = " << booking_id << " AND status = 'RESERVED'; ";
    ss << "IF @@ROWCOUNT = 0 BEGIN ROLLBACK; SELECT 0; END ELSE BEGIN \n";
    ss << "    UPDATE Flights SET seats_available = seats_available + 1 WHERE flight_id = (SELECT flight_id FROM Bookings WHERE booking_id = " << booking_id << "); \n";
    ss << "    COMMIT; SELECT 1; END";

    auto rows = db.executeQuery(ss.str());
    if (!rows.empty() && !rows[0].empty()) {
        try { return std::stoi(rows[0][0]) == 1; } catch (...) { return false; }
    }
    return false;
}

std::vector<Booking> BookingService::getBookingsForFlight(int flight_id) {
    std::vector<Booking> results;
    std::ostringstream ss;
    ss << "SELECT booking_id, passenger_id, flight_id, seat_no, status, payment_amount FROM Bookings WHERE flight_id = " << flight_id;
    auto rows = db.executeQuery(ss.str());
    for (auto &r : rows) {
        if (r.size() < 6) continue;
        Booking b;
        b.booking_id = std::stoi(r[0]);
        b.passenger_id = std::stoi(r[1]);
        b.flight_id = std::stoi(r[2]);
        b.seat_no = r[3];
        b.status = r[4];
        b.payment_amount = std::stod(r[5]);
        results.push_back(b);
    }
    return results;
}

double BookingService::getRevenueForFlight(int flight_id) {
    std::ostringstream ss;
    ss << "SELECT ISNULL(SUM(payment_amount), 0) FROM Bookings WHERE flight_id = " << flight_id << " AND status = 'RESERVED' OR status = 'COMPLETED'";
    auto rows = db.executeQuery(ss.str());
    if (!rows.empty() && !rows[0].empty()) {
        try { return std::stod(rows[0][0]); } catch (...) { return 0.0; }
    }
    return 0.0;
}