# Flight Booking System (C++ + Microsoft SQL Server)

This project is a starter template for a Flight Booking System written in C++ with Microsoft SQL Server (T-SQL) as the backend.

Files added:
- `main.cpp` - simple CLI entry demonstrating operations
- `database.h` / `database.cpp` - ODBC-based SQL Server connection wrapper and query helpers
- `flight.h` / `flight.cpp` - Flight model and operations (search)
- `passenger.h` / `passenger.cpp` - Passenger model and CRUD
- `booking.h` / `booking.cpp` - Booking model, reserve/cancel, ticket generation, revenue report
- `schema.sql` - T-SQL script to create the database tables with constraints

Notes:
- This template uses ODBC (SQL Server ODBC Driver) for portability.
- You'll need to install an ODBC driver for SQL Server and set up a DSN or connection string (see `database.h` comment).
- This is a template: replace connection details and add proper error handling, transactions, and input validation before production use.

Build (example for MSVC / Visual Studio):
1. Create a new Visual Studio project and add the sources.
2. Link against ODBC: add `odbc32.lib` to the linker inputs.

Build (example using g++ on Windows with MinGW-w64):
1. Install MinGW-w64 and ensure g++ is on PATH.
2. Compile with: `g++ -std=c++17 -I. main.cpp database.cpp flight.cpp passenger.cpp booking.cpp -lodbc -o flightapp.exe`

Connection string notes:
- You can use a DSN or a full connection string. Example full connection string:
	`Driver={ODBC Driver 17 for SQL Server};Server=localhost;Database=FlightBookingDB;UID=sa;PWD=YourPassword;Encrypt=no;`
- If using Windows Authentication, omit UID/PWD and add `Trusted_Connection=yes;`.

Running:
1. Execute `schema.sql` on your SQL Server (e.g., using SQL Server Management Studio) to create the `FlightBookingDB` and tables.
2. Update the connection string in `main.cpp`.
3. Build and run the produced executable.

Try it (example run):
1. Create the database and tables using `schema.sql` on your SQL Server instance.
2. Update connection string in `database.h`.
3. Build and run the project from Visual Studio.
