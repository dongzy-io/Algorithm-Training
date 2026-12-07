package cinema;

import java.time.LocalDateTime;
import java.util.*;
import java.util.Locale;

/** Pricing, booking, refunding, seat recommendation and ticket queries. */
public class BookingService {
    public static final double EARLY_RATE=0.8;
    public static final int REFUND_DEADLINE_MIN=30;
    private final CinemaSystem sys;
    public BookingService(CinemaSystem sys){ this.sys=Objects.requireNonNull(sys, "system"); }

    public double price(Screening s, Seat seat, TicketType type){
        if(s==null || seat==null || type==null) throw new IllegalArgumentException("Screening, seat and ticket type must not be null");
        double base=s.getMovie().getBasePrice()*s.getHall().getType().getRate();
        double p=seat.priceFor(base)*type.getRate();
        if(s.getStart().getHour()<12) p*=EARLY_RATE;
        return Math.round(p*100)/100.0;
    }
    public double[] adultPrices(Screening s) {
        if(s==null) throw new IllegalArgumentException("Screening must not be null");
        return new double[]{price(s, new NormalSeat(0,0), TicketType.ADULT), price(s, new VipSeat(0,0), TicketType.ADULT)};
    }

    public List<Ticket> book(int screeningId, List<int[]> seatList, String buyer, TicketType type) throws CinemaException {
        return bookInternal(screeningId, seatList, buyer, type, 0);
    }
    public List<Ticket> book(int screeningId, List<int[]> seatList, User user, TicketType type) throws CinemaException {
        if(user==null) throw new InvalidInputException("User must not be null");
        return bookInternal(screeningId, seatList, user.getName(), type, user.getId());
    }
    private List<Ticket> bookInternal(int screeningId, List<int[]> seatList, String buyer, TicketType type, int userId) throws CinemaException {
        Screening s=sys.getScreening(screeningId);
        synchronized(s) {
            if(!s.getStart().isAfter(sys.getNow())) throw new BookingClosedException("Screening #"+s.getId()+" has already started ("+Fmt.dt(s.getStart())+"); booking closed");
            if(buyer==null || buyer.trim().isEmpty()) throw new InvalidInputException("Buyer name must not be empty");
            if(type==null) throw new InvalidInputException("Ticket type must not be null");
            if(seatList==null || seatList.isEmpty()) throw new InvalidInputException("Select at least one seat");
            Hall h=s.getHall(); Set<Integer> seen=new HashSet<>();
            for(int[] p:seatList) {
                if(p==null || p.length!=2) throw new InvalidSeatException("Each seat must contain exactly two coordinates");
                int r=p[0], c=p[1];
                if(r<0 || r>=h.getRows() || c<0 || c>=h.getCols()) throw new InvalidSeatException("Seat row "+(r+1)+" seat "+(c+1)+" does not exist (hall has "+h.getRows()+" rows x "+h.getCols()+" seats)");
                if(!seen.add(r*h.getCols()+c)) throw new InvalidSeatException("Seat row "+(r+1)+" seat "+(c+1)+" was selected twice");
                if(s.isSold(r,c)) throw new SeatOccupiedException("Seat row "+(r+1)+" seat "+(c+1)+" is already sold");
            }
            List<Ticket> res=new ArrayList<>();
            for(int[] p:seatList) {
                int r=p[0], c=p[1];
                Ticket t=new Ticket(sys.newTicketId(),s.getId(),r,c,buyer.trim(),type,price(s,h.getSeat(r,c),type),userId);
                s.occupy(r,c); sys.putTicket(t); sys.getLedger().recordSale(s,t); res.add(t);
            }
            return res;
        }
    }

    public Ticket refund(int ticketId) throws CinemaException {
        Ticket t=sys.getTicket(ticketId); Screening s=sys.getScreening(t.getScreeningId());
        synchronized(s) {
            if(t.isRefunded()) throw new CinemaException("Ticket "+ticketId+" has already been refunded");
            LocalDateTime deadline=s.getStart().minusMinutes(REFUND_DEADLINE_MIN);
            if(sys.getNow().isAfter(deadline)) throw new RefundNotAllowedException("Refund deadline passed ("+Fmt.dt(deadline)+"); refunds close "+REFUND_DEADLINE_MIN+" minutes before the show");
            s.release(t.getRow(),t.getCol()); t.setRefunded(true); sys.getLedger().recordRefund(s,t); return t;
        }
    }
    public List<Algorithms.SeatGroup> recommend(Screening s,int people,int topN) throws InvalidInputException {
        if(s==null) throw new InvalidInputException("Screening must not be null");
        if(people<1 || people>s.getHall().getCols()) throw new InvalidInputException("Group size must be between 1 and "+s.getHall().getCols());
        if(topN<1) throw new InvalidInputException("topN must be at least 1");
        return Algorithms.recommend(s,people,topN);
    }
    public List<Ticket> ticketsByMovieKeyword(String keyword) throws NotFoundException {
        if(keyword==null || keyword.trim().isEmpty()) throw new IllegalArgumentException("Movie keyword must not be empty");
        List<Ticket> res=new ArrayList<>(); String k=keyword.trim().toLowerCase(Locale.ROOT);
        for(Ticket t:sys.getTickets()) if(sys.getScreening(t.getScreeningId()).getMovie().getName().toLowerCase(Locale.ROOT).contains(k)) res.add(t);
        return res;
    }
    public List<Ticket> ticketsByBuyer(String buyer) {
        if(buyer==null || buyer.trim().isEmpty()) return new ArrayList<>();
        List<Ticket> res=new ArrayList<>();
        for(Ticket t:sys.getTickets()) if(t.getBuyer().equalsIgnoreCase(buyer.trim())) res.add(t);
        return res;
    }
    public List<Ticket> ticketsInRange(String buyer,LocalDateTime from,LocalDateTime to) throws NotFoundException {
        if(from==null || to==null || !from.isBefore(to)) throw new IllegalArgumentException("Time range must be non-null and from must be before to");
        boolean all=buyer==null || buyer.trim().isEmpty(); Map<Integer,LocalDateTime> startOf=new HashMap<>(); List<Ticket> res=new ArrayList<>();
        for(Ticket t:sys.getTickets()) {
            if(!all && !t.getBuyer().equalsIgnoreCase(buyer.trim())) continue;
            LocalDateTime st=sys.getScreening(t.getScreeningId()).getStart(); if(st.isBefore(from)||!st.isBefore(to)) continue;
            startOf.put(t.getId(),st); res.add(t);
        }
        res.sort(Comparator.comparing((Ticket t)->startOf.get(t.getId())).thenComparingInt(Ticket::getId)); return res;
    }
    public Ticket refund(int ticketId,User actor) throws CinemaException {
        if(actor==null) throw new IllegalArgumentException("Actor must not be null");
        Ticket t=sys.getTicket(ticketId); if(!actor.isAdministrator() && t.getUserId()!=actor.getId()) throw new NotFoundException("Ticket "+ticketId+" not found");
        return refund(ticketId);
    }
    public List<Ticket> ticketsOfUser(User actor,LocalDateTime from,LocalDateTime to) throws NotFoundException {
        if(actor==null) throw new IllegalArgumentException("Actor must not be null");
        List<Ticket> res=new ArrayList<>(); for(Ticket t:ticketsInRange("",from,to)) if(t.getUserId()==actor.getId()) res.add(t); return res;
    }
    public List<Ticket> ticketsOfScreening(User actor,int screeningId) throws CinemaException {
        if(actor==null) throw new IllegalArgumentException("Actor must not be null");
        if(!actor.isAdministrator()) throw new PermissionDeniedException("This function is only available to the administrator");
        sys.getScreening(screeningId); List<Ticket> res=new ArrayList<>();
        for(Ticket t:sys.getTickets()) if(t.getScreeningId()==screeningId) res.add(t); return res;
    }
}
