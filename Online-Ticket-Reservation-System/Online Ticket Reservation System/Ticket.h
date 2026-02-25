#include <iostream>
#include <string>
#include <mysql.h>
using namespace std;

class ticket {
private:
    string ticket_id;
    string ticket_type;
    string ticket_price;
    string ticket_status;
    string ticket_date;
    string ticket_time;
    string ticket_seat;
    string ticket_user_id;
    string bus_id;

public:
    ticket() {}
    ticket(string ticket_id, string ticket_type, string ticket_price, string ticket_status, string ticket_date, string ticket_time, string ticket_seat, string ticket_user_id, string bus_id)
        : ticket_id(ticket_id), ticket_type(ticket_type), ticket_price(ticket_price), ticket_status(ticket_status), ticket_date(ticket_date), ticket_time(ticket_time), ticket_seat(ticket_seat), ticket_user_id(ticket_user_id), bus_id(bus_id) {
    }
    void bookTicket(MYSQL* conn, int id);
    void cancelTicket(MYSQL* conn);
    static void viewBookedTickets(MYSQL* conn,int id);
};



	



