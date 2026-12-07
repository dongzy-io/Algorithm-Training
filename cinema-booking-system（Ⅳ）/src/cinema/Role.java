package cinema;

/** Account type: a customer sees only his own orders, the administrator (the company) sees everything. */
public enum Role{
    CUSTOMER("Customer"),
    ADMIN("Administrator");

    private final String label;
    Role(String label){
        this.label=label;
    }
    public String getLabel(){
        return label;
    }
}
