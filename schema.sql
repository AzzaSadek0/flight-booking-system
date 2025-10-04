-- Flight Booking System schema for Microsoft SQL Server (T-SQL)
-- Creates Flights, Passengers, Bookings tables with constraints

CREATE DATABASE FlightBookingDB;
GO

USE FlightBookingDB;
GO

CREATE TABLE Flights (
    flight_id INT IDENTITY(1,1) PRIMARY KEY,
    origin NVARCHAR(100) NOT NULL,
    destination NVARCHAR(100) NOT NULL,
    flight_date DATE NOT NULL,
    flight_time TIME NOT NULL,
    price DECIMAL(10,2) NOT NULL CHECK (price >= 0),
    seats_available INT NOT NULL CHECK (seats_available >= 0)
);
GO

CREATE TABLE Passengers (
    passenger_id INT IDENTITY(1,1) PRIMARY KEY,
    name NVARCHAR(200) NOT NULL,
    email NVARCHAR(200) NULL,
    phone NVARCHAR(50) NULL
);
GO

CREATE TABLE Bookings (
    booking_id INT IDENTITY(1,1) PRIMARY KEY,
    passenger_id INT NOT NULL,
    flight_id INT NOT NULL,
    seat_no NVARCHAR(10) NULL,
    status NVARCHAR(20) NOT NULL DEFAULT 'RESERVED', -- RESERVED, CANCELLED, COMPLETED
    payment_amount DECIMAL(10,2) NOT NULL CHECK (payment_amount >= 0),
    booking_time DATETIME2 NOT NULL DEFAULT SYSUTCDATETIME(),
    CONSTRAINT FK_Booking_Passenger FOREIGN KEY (passenger_id) REFERENCES Passengers(passenger_id) ON DELETE CASCADE,
    CONSTRAINT FK_Booking_Flight FOREIGN KEY (flight_id) REFERENCES Flights(flight_id) ON DELETE CASCADE
);
GO

-- Indexes for common queries
CREATE INDEX IDX_Flights_Origin_Destination_Date ON Flights(origin, destination, flight_date);
CREATE INDEX IDX_Bookings_FlightId ON Bookings(flight_id);
GO

-- Example data (optional)
INSERT INTO Flights (origin, destination, flight_date, flight_time, price, seats_available) VALUES
('New York', 'Los Angeles', '2025-10-15', '08:00', 299.99, 150),
('Chicago', 'Miami', '2025-10-20', '13:30', 199.50, 120);
GO
