package cinema;

/** Thrown when an account tries to use a function that its role does not allow. */
public class PermissionDeniedException extends CinemaException{
    public PermissionDeniedException(String message){ super(message); }
}
