#include "ticket.h"
#include <mysql.h>
#include <iostream>
#include <cstring>
#include <string>
#include <regex>
#include <sstream>


bool isValidDate(const std::string& date) {
    std::regex datePattern(R"(^\d{4}-\d{2}-\d{2}$)");

    if (!std::regex_match(date, datePattern)) {
        return false;
    }

    try {
        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        int day = std::stoi(date.substr(8, 2));

        if (month < 1 || month > 12 || day < 1 || day > 31) {
            return false;
        }

        if (month == 2) { 
            bool isLeapYear = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
            return day <= (isLeapYear ? 29 : 28);
        }

        if (month == 4 || month == 6 || month == 9 || month == 11) {
            return day <= 30;
        }

        return true;
    }
    catch (const std::exception& e) {
        return false;
    }
}

void ticket::bookTicket(MYSQL* conn, int id) {
    if (!conn) {
        std::cerr << "Database connection is not established." << std::endl;
        return;
    }

    std::string ticket_type, ticket_status = "Booked", ticket_date, ticket_time, ticket_seat;
    double ticket_price;
    int bus_number;

    std::cout << "Enter ticket type (e.g., Adult, Child): ";
    std::cin >> ticket_type;

    std::cout << "Enter ticket price: ";
    std::cin >> ticket_price;
    std::cin.ignore();

    while (true) {
        std::cout << "Enter ticket date (YYYY-MM-DD): ";
        std::getline(std::cin, ticket_date);

        if (ticket_date.empty()) {
            std::cerr << "Date cannot be empty. Please enter a valid date." << std::endl;
            continue;
        }

        if (isValidDate(ticket_date)) {
            break;
        }
        else {
            std::cerr << "Invalid date format. Please enter the date in YYYY-MM-DD format." << std::endl;
        }
    }

    std::cout << "Enter ticket time (HH:MM:SS): ";
    std::getline(std::cin, ticket_time);

    std::cout << "Enter ticket seat: ";
    std::getline(std::cin, ticket_seat);

    std::cout << "Enter bus number: ";
    std::cin >> bus_number;
    std::cin.ignore();

    std::string check_bus_query = "SELECT bus_id FROM buses WHERE bus_number = ?";
    MYSQL_STMT* check_stmt = mysql_stmt_init(conn);

    if (!check_stmt) {
        std::cerr << "Failed to initialize statement: " << mysql_error(conn) << std::endl;
        return;
    }

    if (mysql_stmt_prepare(check_stmt, check_bus_query.c_str(), check_bus_query.length())) {
        std::cerr << "Statement preparation failed: " << mysql_stmt_error(check_stmt) << std::endl;
        mysql_stmt_close(check_stmt);
        return;
    }

    MYSQL_BIND check_bind[1];
    memset(check_bind, 0, sizeof(check_bind));

    check_bind[0].buffer_type = MYSQL_TYPE_LONG;
    check_bind[0].buffer = &bus_number;

    if (mysql_stmt_bind_param(check_stmt, check_bind) || mysql_stmt_execute(check_stmt)) {
        std::cerr << "Execution failed: " << mysql_stmt_error(check_stmt) << std::endl;
        mysql_stmt_close(check_stmt);
        return;
    }

    if (mysql_stmt_store_result(check_stmt)) {
        std::cerr << "Failed to store result: " << mysql_stmt_error(check_stmt) << std::endl;
        mysql_stmt_close(check_stmt);
        return;
    }

    int bus_id;
    MYSQL_BIND fetch_bind[1];
    memset(fetch_bind, 0, sizeof(fetch_bind));

    fetch_bind[0].buffer_type = MYSQL_TYPE_LONG;
    fetch_bind[0].buffer = &bus_id;

    if (mysql_stmt_bind_result(check_stmt, fetch_bind)) {
        std::cerr << "Failed to bind result: " << mysql_stmt_error(check_stmt) << std::endl;
        mysql_stmt_close(check_stmt);
        return;
    }

    if (mysql_stmt_fetch(check_stmt) != 0) {
        std::cerr << "Bus number not found. Cannot create a ticket without a valid bus." << std::endl;
        mysql_stmt_close(check_stmt);
        return;
    }

    mysql_stmt_close(check_stmt);

    const char* query = "INSERT INTO tickets(ticket_type, ticket_price, ticket_status, ticket_date, ticket_time, ticket_seat, ticket_user_id, bus_id) "
        "VALUES (?, ?, ?, ?, ?, ?, ?, ?)";

    MYSQL_STMT* stmt = mysql_stmt_init(conn);
    if (!stmt) {
        std::cerr << "Failed to initialize statement: " << mysql_error(conn) << std::endl;
        return;
    }

    if (mysql_stmt_prepare(stmt, query, strlen(query))) {
        std::cerr << "Statement preparation failed: " << mysql_stmt_error(stmt) << std::endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND bind[8];
    memset(bind, 0, sizeof(bind));

    bind[0].buffer_type = MYSQL_TYPE_STRING;
    bind[0].buffer = (void*)ticket_type.c_str();
    bind[0].buffer_length = ticket_type.length();

    bind[1].buffer_type = MYSQL_TYPE_DOUBLE;
    bind[1].buffer = &ticket_price;

    bind[2].buffer_type = MYSQL_TYPE_STRING;
    bind[2].buffer = (void*)ticket_status.c_str();
    bind[2].buffer_length = ticket_status.length();

    bind[3].buffer_type = MYSQL_TYPE_STRING;
    bind[3].buffer = (void*)ticket_date.c_str();
    bind[3].buffer_length = ticket_date.length();

    bind[4].buffer_type = MYSQL_TYPE_STRING;
    bind[4].buffer = (void*)ticket_time.c_str();
    bind[4].buffer_length = ticket_time.length();

    bind[5].buffer_type = MYSQL_TYPE_STRING;
    bind[5].buffer = (void*)ticket_seat.c_str();
    bind[5].buffer_length = ticket_seat.length();

    bind[6].buffer_type = MYSQL_TYPE_LONG;
    bind[6].buffer = &id; 

    bind[7].buffer_type = MYSQL_TYPE_LONG;
    bind[7].buffer = &bus_id;

    if (mysql_stmt_bind_param(stmt, bind) || mysql_stmt_execute(stmt)) {
        std::cerr << "Ticket creation failed: " << mysql_stmt_error(stmt) << std::endl;
    }
    else {
        std::cout << "Ticket successfully created for user ID: " << id << std::endl;

        const char* update_query = "UPDATE buses SET available_seats = available_seats - 1 WHERE bus_id = ?";
        MYSQL_STMT* update_stmt = mysql_stmt_init(conn);

        if (update_stmt) {
            if (mysql_stmt_prepare(update_stmt, update_query, strlen(update_query)) == 0) {
                MYSQL_BIND update_bind[1];
                memset(update_bind, 0, sizeof(update_bind));

                update_bind[0].buffer_type = MYSQL_TYPE_LONG;
                update_bind[0].buffer = &bus_id;

                if (mysql_stmt_bind_param(update_stmt, update_bind) == 0) {
                    if (mysql_stmt_execute(update_stmt) != 0) {
                        std::cerr << "Failed to decrement available seats: " << mysql_stmt_error(update_stmt) << std::endl;
                    }
                }
                else {
                    std::cerr << "Failed to bind parameters for seat decrement: " << mysql_stmt_error(update_stmt) << std::endl;
                }
            }
            else {
                std::cerr << "Failed to prepare the update statement: " << mysql_stmt_error(update_stmt) << std::endl;
            }
            mysql_stmt_close(update_stmt);
        }
        else {
            std::cerr << "Failed to initialize the update statement: " << mysql_error(conn) << std::endl;
		}
	}
	mysql_stmt_close(stmt);
}

void ticket::cancelTicket(MYSQL* conn) {
    if (!conn) {
        std::cerr << "Database connection is not established." << std::endl;
        return;
    }

    int ticket_id;
    double ticket_price = 0.0, refund_amount = 0.0;

    std::cout << "Enter the ticket ID to cancel: ";
    std::cin >> ticket_id;

    const char* query = "SELECT ticket_price, bus_id FROM tickets WHERE ticket_id = ?";
    MYSQL_STMT* stmt = mysql_stmt_init(conn);
    if (!stmt) {
        std::cerr << "Failed to initialize statement: " << mysql_error(conn) << std::endl;
        return;
    }

    if (mysql_stmt_prepare(stmt, query, strlen(query))) {
        std::cerr << "Statement preparation failed: " << mysql_stmt_error(stmt) << std::endl;
        mysql_stmt_close(stmt);
        return;
    }

    int bus_id = 0; 
    MYSQL_BIND bind_param[1];
    memset(bind_param, 0, sizeof(bind_param));
    bind_param[0].buffer_type = MYSQL_TYPE_LONG;
    bind_param[0].buffer = &ticket_id;

    if (mysql_stmt_bind_param(stmt, bind_param)) {
        std::cerr << "Binding parameters failed: " << mysql_stmt_error(stmt) << std::endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND result_bind[2];
    memset(result_bind, 0, sizeof(result_bind));

    result_bind[0].buffer_type = MYSQL_TYPE_DOUBLE;
    result_bind[0].buffer = &ticket_price;

    result_bind[1].buffer_type = MYSQL_TYPE_LONG;
    result_bind[1].buffer = &bus_id;

    if (mysql_stmt_bind_result(stmt, result_bind)) {
        std::cerr << "Binding result failed: " << mysql_stmt_error(stmt) << std::endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt) || mysql_stmt_fetch(stmt) != 0) {
        std::cerr << "Invalid Ticket ID or Ticket not found." << std::endl;
        mysql_stmt_close(stmt);
        return;
    }
    mysql_stmt_close(stmt);

    refund_amount = ticket_price * 0.75;

    const char* delete_query = "DELETE FROM tickets WHERE ticket_id = ?";
    MYSQL_STMT* delete_stmt = mysql_stmt_init(conn);
    if (!delete_stmt) {
        std::cerr << "Failed to initialize delete statement: " << mysql_error(conn) << std::endl;
        return;
    }

    if (mysql_stmt_prepare(delete_stmt, delete_query, strlen(delete_query))) {
        std::cerr << "Delete statement preparation failed: " << mysql_stmt_error(delete_stmt) << std::endl;
        mysql_stmt_close(delete_stmt);
        return;
    }

    MYSQL_BIND delete_bind[1];
    memset(delete_bind, 0, sizeof(delete_bind));
    delete_bind[0].buffer_type = MYSQL_TYPE_LONG;
    delete_bind[0].buffer = &ticket_id;

    if (mysql_stmt_bind_param(delete_stmt, delete_bind)) {
        std::cerr << "Binding delete parameters failed: " << mysql_stmt_error(delete_stmt) << std::endl;
        mysql_stmt_close(delete_stmt);
        return;
    }

    if (mysql_stmt_execute(delete_stmt)) {
        std::cerr << "Failed to cancel the ticket: " << mysql_stmt_error(delete_stmt) << std::endl;
        mysql_stmt_close(delete_stmt);
        return;
    }
    mysql_stmt_close(delete_stmt);

    std::cout << "Ticket successfully canceled.\n";
    std::cout << "Refund Amount: " << refund_amount << " rupees." << std::endl;

    const char* update_query = "UPDATE buses SET available_seats = available_seats + 1 WHERE bus_id = ?";
    MYSQL_STMT* update_stmt = mysql_stmt_init(conn);
    if (!update_stmt) {
        std::cerr << "Failed to initialize update statement: " << mysql_error(conn) << std::endl;
        return;
    }

    if (mysql_stmt_prepare(update_stmt, update_query, strlen(update_query))) {
        std::cerr << "Update statement preparation failed: " << mysql_stmt_error(update_stmt) << std::endl;
        mysql_stmt_close(update_stmt);
        return;
    }

    MYSQL_BIND update_bind[1];
    memset(update_bind, 0, sizeof(update_bind));
    update_bind[0].buffer_type = MYSQL_TYPE_LONG;
    update_bind[0].buffer = &bus_id;

    if (mysql_stmt_bind_param(update_stmt, update_bind)) {
        std::cerr << "Binding update parameters failed: " << mysql_stmt_error(update_stmt) << std::endl;
        mysql_stmt_close(update_stmt);
        return;
    }

    if (mysql_stmt_execute(update_stmt)) {
        std::cerr << "Failed to update available seats: " << mysql_stmt_error(update_stmt) << std::endl;
    }

    mysql_stmt_close(update_stmt);
}

void ticket::viewBookedTickets(MYSQL* conn, int user_id) {
    if (!conn) {
        std::cerr << "Database connection is not established." << std::endl;
        return;
    }

    const char* query = "SELECT ticket_id, ticket_type, ticket_price, ticket_date, ticket_time, ticket_seat, ticket_status FROM tickets WHERE ticket_user_id = ?";
    MYSQL_STMT* stmt = mysql_stmt_init(conn);
    if (!stmt) {
        std::cerr << "Failed to initialize statement: " << mysql_error(conn) << std::endl;
        return;
    }

    if (mysql_stmt_prepare(stmt, query, strlen(query))) {
        std::cerr << "Statement preparation failed: " << mysql_stmt_error(stmt) << std::endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND bind[1];
    memset(bind, 0, sizeof(bind));

    bind[0].buffer_type = MYSQL_TYPE_LONG;
    bind[0].buffer = &user_id;

    if (mysql_stmt_bind_param(stmt, bind)) {
        std::cerr << "Binding parameters failed: " << mysql_stmt_error(stmt) << std::endl;
        mysql_stmt_close(stmt);
        return;
    }

    if (mysql_stmt_execute(stmt)) {
        std::cerr << "Execution failed: " << mysql_stmt_error(stmt) << std::endl;
        mysql_stmt_close(stmt);
        return;
    }

    MYSQL_BIND result_bind[7];
    memset(result_bind, 0, sizeof(result_bind));

    int ticket_id;
    char ticket_type[100], ticket_date[20], ticket_time[20], ticket_seat[50], ticket_status[20];
    double ticket_price;

    result_bind[0].buffer_type = MYSQL_TYPE_LONG;
    result_bind[0].buffer = &ticket_id;

    result_bind[1].buffer_type = MYSQL_TYPE_STRING;
    result_bind[1].buffer = ticket_type;
    result_bind[1].buffer_length = sizeof(ticket_type);

    result_bind[2].buffer_type = MYSQL_TYPE_DOUBLE;
    result_bind[2].buffer = &ticket_price;

    result_bind[3].buffer_type = MYSQL_TYPE_STRING;
    result_bind[3].buffer = ticket_date;
    result_bind[3].buffer_length = sizeof(ticket_date);

    result_bind[4].buffer_type = MYSQL_TYPE_STRING;
    result_bind[4].buffer = ticket_time;
    result_bind[4].buffer_length = sizeof(ticket_time);

    result_bind[5].buffer_type = MYSQL_TYPE_STRING;
    result_bind[5].buffer = ticket_seat;
    result_bind[5].buffer_length = sizeof(ticket_seat);

    result_bind[6].buffer_type = MYSQL_TYPE_STRING;
    result_bind[6].buffer = ticket_status;
    result_bind[6].buffer_length = sizeof(ticket_status);

    if (mysql_stmt_bind_result(stmt, result_bind)) {
        std::cerr << "Binding result failed: " << mysql_stmt_error(stmt) << std::endl;
        mysql_stmt_close(stmt);
        return;
    }

    std::cout << "Tickets booked by user ID: " << user_id << std::endl;
    std::cout << "-------------------------------------------------" << std::endl;
    bool hasTickets = false;
    while (mysql_stmt_fetch(stmt) == 0) {
        hasTickets = true;
        std::cout << "Ticket ID: " << ticket_id << std::endl;
        std::cout << "Ticket Type: " << ticket_type << std::endl;
        std::cout << "Ticket Price: " << ticket_price << std::endl;
        std::cout << "Ticket Date: " << ticket_date << std::endl;
        std::cout << "Ticket Time: " << ticket_time << std::endl;
        std::cout << "Ticket Seat: " << ticket_seat << std::endl;
        std::cout << "Ticket Status: " << ticket_status << std::endl;
        std::cout << "-------------------------------------------------" << std::endl;
    }

    if (!hasTickets) {
        std::cout << "No tickets found for user ID: " << user_id << std::endl;
    }

    mysql_stmt_close(stmt);
}

