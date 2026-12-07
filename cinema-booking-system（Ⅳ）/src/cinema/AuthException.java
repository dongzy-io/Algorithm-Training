package cinema;

/** Thrown when the user name or the password is wrong. */
public class AuthException extends CinemaException{
    public AuthException(String message){ super(message); }
}
