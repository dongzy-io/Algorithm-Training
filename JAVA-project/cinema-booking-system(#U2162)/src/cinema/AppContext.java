package cinema;

/** Shared application services and persistence entry point for the GUI. */
public final class AppContext {
    public static final String DATA_FILE = "cinema.dat";
    public final CinemaSystem system;
    public final ScheduleService schedule;
    public final BookingService booking;
    public final StatsService stats;
    public final CityService cityService;
    public final UserService userService;

    public AppContext() {
        CinemaSystem loaded = CinemaSystem.load(DATA_FILE);
        system = loaded != null ? loaded : SampleData.build();
        schedule = new ScheduleService(system);
        booking = new BookingService(system);
        stats = new StatsService(system, booking);
        cityService = new CityService(system, schedule);
        userService = new UserService(system);
        save();
    }
    public void save() { system.save(DATA_FILE); }
}
