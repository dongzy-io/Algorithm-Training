package cinema;
import java.io.Serializable;

/** A sold ticket (order line). */
public class Ticket implements Serializable {
    private static final long serialVersionUID = 1L;
    private final int id, screeningId, row, col;
    private final String buyer;
    private final TicketType type;
    private final double price;
    private boolean refunded;
    private int userId; // owner account; 0 = counter purchase

    public Ticket(int id, int screeningId, int row, int col, String buyer, TicketType type, double price) {
        this(id, screeningId, row, col, buyer, type, price, 0);
    }
    public Ticket(int id, int screeningId, int row, int col, String buyer, TicketType type, double price, int userId) {
        this.id=id; this.screeningId=screeningId; this.row=row; this.col=col;
        this.buyer=buyer; this.type=type; this.price=price; this.userId=userId;
    }
    public int getId() { return id; }
    public int getScreeningId() { return screeningId; }
    public int getRow() { return row; }
    public int getCol() { return col; }
    public String getBuyer() { return buyer; }
    public TicketType getType() { return type; }
    public double getPrice() { return price; }
    public int getUserId(){ return userId; }
    public void setUserId(int userId){ this.userId=userId; }
    public boolean isRefunded() { return refunded; }
    public void setRefunded(boolean refunded) { this.refunded = refunded; }
}
