package cinema;

import java.nio.charset.StandardCharsets;
import java.security.MessageDigest;
import java.security.NoSuchAlgorithmException;
import java.util.List;

/** Accounts: registration, login and role checks. The first start creates the administrator account. */
public class UserService{
    public static final String DEFAULT_ADMIN="admin";
    public static final String DEFAULT_ADMIN_PASSWORD="admin123";
    private final CinemaSystem sys;

    public UserService(CinemaSystem sys){
        this.sys=sys;
        if(sys.getUsers().isEmpty())
            sys.addUser(new User(sys.newUserId(), DEFAULT_ADMIN, hash(DEFAULT_ADMIN, DEFAULT_ADMIN_PASSWORD), Role.ADMIN));
    }

    /** SHA-256 of "name:password" (the lower-case name acts as a salt), written in hex. */
    private static String hash(String name, String password){
        try{
            MessageDigest md=MessageDigest.getInstance("SHA-256");
            byte[] d=md.digest((name.toLowerCase()+":"+password).getBytes(StandardCharsets.UTF_8));
            StringBuilder sb=new StringBuilder();
            for(byte b:d)
                sb.append(String.format("%02x", b));
            return sb.toString();
        }catch(NoSuchAlgorithmException e){
            throw new IllegalStateException("SHA-256 is not available", e);
        }
    }

    public List<User> allUsers(){
        return sys.getUsers();
    }

    /** The account with this name (case-insensitive), or null. */
    public User find(String name){
        for(User u:sys.getUsers())
            if(u.getName().equalsIgnoreCase(name))
                return u;
        return null;
    }

    /** Creates a customer account. */
    public User register(String name, String password) throws InvalidInputException{
        name=name.trim();
        if(!name.matches("[A-Za-z0-9_]{3,16}"))
            throw new InvalidInputException("User name must have 3-16 letters, digits or underscores");
        if(password.length()<6)
            throw new InvalidInputException("Password must have at least 6 characters");
        if(find(name)!=null)
            throw new InvalidInputException("User name \""+name+"\" is already taken");
        User u=new User(sys.newUserId(), name, hash(name, password), Role.CUSTOMER);
        sys.addUser(u);
        return u;
    }

    /** Same message for an unknown name and a wrong password, so that names cannot be probed. */
    public User login(String name, String password) throws AuthException{
        User u=find(name.trim());
        if(u==null||!u.checkPassword(hash(u.getName(), password)))
            throw new AuthException("Wrong user name or password");
        return u;
    }

    public void requireAdmin(User u) throws PermissionDeniedException{
        if(u==null||!u.isAdministrator())
            throw new PermissionDeniedException("This function is only available to the administrator");
    }
}
