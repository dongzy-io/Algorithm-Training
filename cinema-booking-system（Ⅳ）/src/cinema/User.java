package cinema;

import java.io.Serializable;

/** An account. Only the hash of the password is stored. */
public class User implements Serializable{
    private static final long serialVersionUID=1L;
    private final int id;
    private final String name;
    private final String passwordHash;
    private final Role role;
    public User(int id, String name, String passwordHash, Role role){
        this.id=id;
        this.name=name;
        this.passwordHash=passwordHash;
        this.role=role;
    }
    public int getId(){ return id; }
    public String getName(){ return name; }
    public Role getRole(){ return role; }
    public boolean isAdministrator(){ return role==Role.ADMIN; }
    public boolean checkPassword(String hash){ return passwordHash.equals(hash); }
}
