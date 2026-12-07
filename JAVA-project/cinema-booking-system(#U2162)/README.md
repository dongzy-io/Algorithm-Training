# Cinema Booking System (Java Swing + console)

Requires JDK 17 or newer (developed and tested with JDK 21).

## Build and run

    javac -encoding UTF-8 -d out src/cinema/*.java
    java -Dfile.encoding=UTF-8 -Dstdout.encoding=UTF-8 -cp out cinema.Main

### Desktop GUI

    javac -encoding UTF-8 -d out src/cinema/*.java
    java -cp out cinema.GuiMain

Or use `run-gui.bat` on Windows and `run-gui.sh` on Linux/macOS. The GUI includes login and registration, movie browsing, upcoming screenings, interactive seat selection and booking, ticket history/refunds, admin movie and screening creation, and movie sales statistics. The original console entry point (`cinema.Main`) is retained.

`run.bat` (Windows) and `run.sh` (Linux/macOS) only run these two commands for you; you can ignore them
when you start the program from an IDE (run class `cinema.Main`).

Data is stored in `cinema.dat` in the working directory (created on first start, loaded automatically
afterwards). Delete the file to get the sample data again.

## Self-check (optional)

    javac -encoding UTF-8 -cp out -d out test/cinema/SelfCheck.java
    java -cp out cinema.SelfCheck

Compares the algorithms and the revenue ledger with brute-force versions on random inputs.

## Source layout (package `cinema`)

| Layer | Classes |
|---|---|
| UI | Main |
| Services | ScheduleService, BookingService, StatsService, CityService |
| Data container | CinemaSystem (persistence), Ledger (incremental revenue counters), SampleData |
| Algorithms | Algorithms |
| Entities | City, Cinema, Hall, Seat / NormalSeat / VipSeat, Movie, Screening, Ticket, HallType, TicketType, Priced |
| Exceptions | CinemaException and 7 subclasses |

## Weekly queries (main menu item 7)

The system works in 7-day weeks counted from a week base (sample data: Sat 2026-11-28) and the current week
follows the simulated clock. For every query the time slot defaults to the current week; a slot can be typed as
a date (`2026-11-29`, end = end of that day) or a date-time (`2026-11-29 18:00`). Screenings are selected by start time.

| Menu | Given | Result |
|---|---|---|
| 1 | cinema + time slot | all movies in the slot with hall, prices, sold/capacity, occupancy |
| 2 | cinema + movie | all showtimes of the movie in the cinema with hall and occupancy, per-day counts |
| 3 | movie + time slot | every cinema showing it (grid location), with halls, showtimes, occupancy |
| 4 | buyer (or all) + time slot | tickets bought for the week (valid / refunded, total price) |
| 5 | - | shows the current week |

## Accounts and roles

The program starts with a login screen. A new customer account can be registered there; the first start also
creates the administrator account (user `admin`, password `admin123`; change it in `UserService` before handing in).
Passwords are stored as SHA-256 hashes.

| | Customer | Administrator (the company) |
|---|---|---|
| Cinemas, schedule, prices, seat map (sold / free only), occupancy | yes | yes |
| Book seats | for his own account | at the counter, typing a buyer name (no account) |
| Own tickets, weekly tickets, refund | only his own | all |
| Tickets and names of other people | no (a foreign ticket id is reported as "not found") | yes |
| Statistics, revenue, administration, clock, user list, buyers of a screening | no | yes |

Tickets store the id of the owner account (`Ticket.userId`, 0 = sold at the counter). The ownership checks are in
`BookingService` (`refund`, `ticketsOfUser`, `ticketsOfScreening`), so they hold no matter which menu is used.

## GUI (Swing)

A desktop GUI entry point has been added without replacing the original console program.

- Windows: run `run-gui.bat`
- Linux/macOS: run `./run-gui.sh`
- GUI entry point: `cinema.GuiMain`
- Default administrator: `admin` / `admin123`

The desktop GUI reuses the existing services and `cinema.dat` persistence. The original console UI is retained as a separate entry point.
