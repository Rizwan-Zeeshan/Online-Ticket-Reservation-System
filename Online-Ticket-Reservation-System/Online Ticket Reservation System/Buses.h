#ifndef BUSES_H
#define BUSES_H

#include <iostream>
#include <vector>
#include <string>
#include <mysql.h>
#include <cstring>
#include <sstream>
#include <limits>

using namespace std;

class Bus {
private:
    string busNumber;
    string driverName;
    string departureCity;
    string destinationCity;
    vector<string> route;
    int totalSeats;
    int availableSeats;

    vector<string> deserializeRoute(const string& serializedRoute) {
        vector<string> route;
        stringstream ss(serializedRoute);
        string city;
        while (getline(ss, city, ',')) {
            route.push_back(city);
        }
        return route;
    }

    string serializeRoute(const vector<string>& route) {
        string serializedRoute;
        for (size_t i = 0; i < route.size(); ++i) {
            serializedRoute += route[i];
            if (i != route.size() - 1) {
                serializedRoute += ",";
            }
        }
        return serializedRoute;
    }

    string serializeRoute1(const vector<string>& routeCities) {
        stringstream ss;
        for (size_t i = 0; i < routeCities.size(); ++i) {
            if (i > 0) ss << ",";
            ss << routeCities[i];
        }
        return ss.str();
    }

public:
    Bus() {}

    Bus(string busNumber, string driverName, string departureCity, string destinationCity, vector<string> route, int totalSeats)
        : busNumber(busNumber), driverName(driverName), departureCity(departureCity), destinationCity(destinationCity), route(route), totalSeats(totalSeats), availableSeats(totalSeats) {
    }

    void displayBusInfo() const {
        cout << "Bus Number: " << busNumber << endl;
        cout << "Driver Name: " << driverName << endl;
        cout << "Departure City: " << departureCity << endl;
        cout << "Destination City: " << destinationCity << endl;
        cout << "Route: ";
        for (const auto& city : route) {
            cout << city << " ";
        }
        cout << endl;
        cout << "Total Seats: " << totalSeats << endl;
        cout << "Available Seats: " << availableSeats << endl;
    }

    void addBusToDatabase(MYSQL* conn) {
        MYSQL_STMT* stmt;
        MYSQL_BIND bind[7];
        string busNumber, driverName, departureCity, destinationCity;
        vector<string> route;
        int totalSeats, availableSeats;

        cout << "Enter Bus Number and Driver Name: ";
        cin >> busNumber >> ws;
        getline(cin, driverName);

        cout << "Enter Departure City: ";
        getline(cin, departureCity);

        cout << "Enter Destination City: ";
        getline(cin, destinationCity);

        cout << "Enter Total Seats: ";
        cin >> totalSeats;
        cin.ignore();

        cout << "Enter Available Seats: ";
        cin >> availableSeats;
        cin.ignore();

        cout << "Enter Route (enter cities one by one, type '-1' to finish):\n";
        string city;
        while (true) {
            cout << "Enter a city (or '-1' to finish): ";
            getline(cin, city);
            if (city == "-1") {
                break;
            }
            route.push_back(city);
        }

        string serializedRoute = serializeRoute(route);

        string query = "INSERT INTO buses(bus_number, driver_name, departure_city, destination_city, route, total_seats, available_seats) "
            "VALUES (?, ?, ?, ?, ?, ?, ?)";

        stmt = mysql_stmt_init(conn);
        if (!stmt) {
            cerr << "mysql_stmt_init() failed" << endl;
            return;
        }

        if (mysql_stmt_prepare(stmt, query.c_str(), query.length())) {
            cerr << "mysql_stmt_prepare() failed: " << mysql_stmt_error(stmt) << endl;
            mysql_stmt_close(stmt);
            return;
        }

        memset(bind, 0, sizeof(bind));

        bind[0].buffer_type = MYSQL_TYPE_STRING;
        bind[0].buffer = (char*)busNumber.c_str();
        bind[0].buffer_length = busNumber.length() + 1;

        bind[1].buffer_type = MYSQL_TYPE_STRING;
        bind[1].buffer = (char*)driverName.c_str();
        bind[1].buffer_length = driverName.length() + 1;

        bind[2].buffer_type = MYSQL_TYPE_STRING;
        bind[2].buffer = (char*)departureCity.c_str();
        bind[2].buffer_length = departureCity.length() + 1;

        bind[3].buffer_type = MYSQL_TYPE_STRING;
        bind[3].buffer = (char*)destinationCity.c_str();
        bind[3].buffer_length = destinationCity.length() + 1;

        bind[4].buffer_type = MYSQL_TYPE_STRING;
        bind[4].buffer = (char*)serializedRoute.c_str();
        bind[4].buffer_length = serializedRoute.length() + 1;

        bind[5].buffer_type = MYSQL_TYPE_LONG;
        bind[5].buffer = (char*)&totalSeats;
        bind[5].buffer_length = sizeof(totalSeats);

        bind[6].buffer_type = MYSQL_TYPE_LONG;
        bind[6].buffer = (char*)&availableSeats;
        bind[6].buffer_length = sizeof(availableSeats);

        if (mysql_stmt_bind_param(stmt, bind)) {
            cerr << "mysql_stmt_bind_param() failed: " << mysql_stmt_error(stmt) << endl;
            mysql_stmt_close(stmt);
            return;
        }

        if (mysql_stmt_execute(stmt)) {
            cerr << "mysql_stmt_execute() failed: " << mysql_stmt_error(stmt) << endl;
        }
        else {
            cout << "Bus added successfully to the database!" << endl;
        }

        mysql_stmt_close(stmt);
    }

    void updateBus(MYSQL* conn) 
    {
        string busNumber, driverName, departureCity, destinationCity, serializedRoute;
        int totalSeats = -1, availableSeats = -1;

        cout << "Enter Bus Number to update: ";
        cin >> busNumber;

        string checkQuery = "SELECT * FROM buses WHERE bus_number = ?";
        MYSQL_STMT* stmt = mysql_stmt_init(conn);
        if (!stmt || mysql_stmt_prepare(stmt, checkQuery.c_str(), static_cast<unsigned long>(checkQuery.length()))) {
            cerr << "Failed to prepare check query." << endl;
            mysql_stmt_close(stmt);
            return;
        }

        MYSQL_BIND bind_check[1];
        memset(bind_check, 0, sizeof(bind_check));
        bind_check[0].buffer_type = MYSQL_TYPE_STRING;
        bind_check[0].buffer = (char*)busNumber.c_str();
        bind_check[0].buffer_length = busNumber.length();

        if (mysql_stmt_bind_param(stmt, bind_check) || mysql_stmt_execute(stmt) || mysql_stmt_store_result(stmt)) {
            cerr << "Bus not found!" << endl;
            mysql_stmt_close(stmt);
            return;
        }
        if (mysql_stmt_num_rows(stmt) == 0) {
            cout << "Bus not found!" << endl;
            mysql_stmt_close(stmt);
            return;
        }
        mysql_stmt_close(stmt);

        cout << "Enter Driver Name (Enter 'no' to keep current value): ";
        cin >> driverName;
        if (driverName == "no") driverName = "";

        cout << "Enter Departure City (Enter 'no' to keep current value): ";
        cin >> departureCity;
        if (departureCity == "no") departureCity = "";

        cout << "Enter Destination City (Enter 'no' to keep current value): ";
        cin >> destinationCity;
        if (destinationCity == "no") destinationCity = "";

        vector<string> routeCities;
        string city;
        cout << "Enter Route cities one by one (Enter 'done' to finish):" << endl;
        while (true) {
            cout << "Enter a city (or 'done' to finish): ";
            cin >> city;
            if (city == "done") break;
            routeCities.push_back(city);
        }

        if (!routeCities.empty()) {
            serializedRoute = serializeRoute1(routeCities);
        }

        cout << "Enter Total Seats (Enter -1 to keep current value): ";
        cin >> totalSeats;

        cout << "Enter Available Seats (Enter -1 to keep current value): ";
        cin >> availableSeats;

        stringstream queryStream;
        queryStream << "UPDATE buses SET ";
        vector<string> updateFields;
        vector<MYSQL_BIND> binds;

        if (!driverName.empty()) {
            updateFields.push_back("driver_name = ?");
            MYSQL_BIND bind = { 0 };
            bind.buffer_type = MYSQL_TYPE_STRING;
            bind.buffer = (char*)driverName.c_str();
            bind.buffer_length = driverName.length();
            binds.push_back(bind);
        }

        if (!departureCity.empty()) {
            updateFields.push_back("departure_city = ?");
            MYSQL_BIND bind = { 0 };
            bind.buffer_type = MYSQL_TYPE_STRING;
            bind.buffer = (char*)departureCity.c_str();
            bind.buffer_length = departureCity.length();
            binds.push_back(bind);
        }

        if (!destinationCity.empty()) {
            updateFields.push_back("destination_city = ?");
            MYSQL_BIND bind = { 0 };
            bind.buffer_type = MYSQL_TYPE_STRING;
            bind.buffer = (char*)destinationCity.c_str();
            bind.buffer_length = destinationCity.length();
            binds.push_back(bind);
        }

        if (!serializedRoute.empty()) {
            updateFields.push_back("route = ?");
            MYSQL_BIND bind = { 0 };
            bind.buffer_type = MYSQL_TYPE_STRING;
            bind.buffer = (char*)serializedRoute.c_str();
            bind.buffer_length = serializedRoute.length();
            binds.push_back(bind);
        }

        if (totalSeats != -1) {
            updateFields.push_back("total_seats = ?");
            MYSQL_BIND bind = { 0 };
            bind.buffer_type = MYSQL_TYPE_LONG;
            bind.buffer = (char*)&totalSeats;
            binds.push_back(bind);
        }

        if (availableSeats != -1) {
            updateFields.push_back("available_seats = ?");
            MYSQL_BIND bind = { 0 };
            bind.buffer_type = MYSQL_TYPE_LONG;
            bind.buffer = (char*)&availableSeats;
            binds.push_back(bind);
        }

        for (size_t i = 0; i < updateFields.size(); ++i) {
            if (i > 0) queryStream << ", "; 
            queryStream << updateFields[i];
        }
        queryStream << " WHERE bus_number = ?";        
        string updateQuery = queryStream.str();

        MYSQL_BIND bind_bus = { 0 };
        bind_bus.buffer_type = MYSQL_TYPE_STRING;
        bind_bus.buffer = (char*)busNumber.c_str();
        bind_bus.buffer_length = busNumber.length();
        binds.push_back(bind_bus);

        stmt = mysql_stmt_init(conn);
        if (!stmt || mysql_stmt_prepare(stmt, updateQuery.c_str(), updateQuery.length())) {
            cerr << "Failed to prepare update query." << endl;
            mysql_stmt_close(stmt);
            return;
        }

        if (mysql_stmt_bind_param(stmt, binds.data()) || mysql_stmt_execute(stmt)) {
            cerr << "Failed to execute update query." << endl;
            mysql_stmt_close(stmt);
            return;
        }

        cout << "Bus updated successfully!" << endl;
        mysql_stmt_close(stmt);
    }

    void deleteBus(MYSQL* conn) {
        string busNumber;
        cout << "Enter Bus Number to delete: ";
        cin >> busNumber;

        string query = "DELETE FROM buses WHERE bus_number = ?";
        MYSQL_STMT* stmt = mysql_stmt_init(conn);
        if (!stmt) {
            cerr << "mysql_stmt_init() failed" << endl;
            return;
        }

        if (mysql_stmt_prepare(stmt, query.c_str(), query.length())) {
            cerr << "mysql_stmt_prepare() failed: " << mysql_stmt_error(stmt) << endl;
            mysql_stmt_close(stmt);
            return;
        }

        MYSQL_BIND bind[1];
        memset(bind, 0, sizeof(bind));
        bind[0].buffer_type = MYSQL_TYPE_STRING;
        bind[0].buffer = (char*)busNumber.c_str();
        bind[0].buffer_length = busNumber.length() + 1;

        if (mysql_stmt_bind_param(stmt, bind)) {
            cerr << "mysql_stmt_bind_param() failed: " << mysql_stmt_error(stmt) << endl;
            mysql_stmt_close(stmt);
            return;
        }

        if (mysql_stmt_execute(stmt)) {
            cerr << "mysql_stmt_execute() failed: " << mysql_stmt_error(stmt) << endl;
        }
        else {
            cout << "Bus deleted successfully!" << endl;
        }

        mysql_stmt_close(stmt);
    }

    void displayAllBuses(MYSQL* conn) {
        string query = "SELECT * FROM buses";
        MYSQL_STMT* stmt = mysql_stmt_init(conn);
        if (!stmt) {
            cerr << "mysql_stmt_init() failed" << endl;
            return;
        }

        if (mysql_stmt_prepare(stmt, query.c_str(), static_cast<unsigned long>(query.length()))) {
            cerr << "mysql_stmt_prepare() failed: " << mysql_stmt_error(stmt) << endl;
            mysql_stmt_close(stmt);
            return;
        }

        if (mysql_stmt_execute(stmt)) {
            cerr << "mysql_stmt_execute() failed: " << mysql_stmt_error(stmt) << endl;
            mysql_stmt_close(stmt);
            return;
        }

        MYSQL_RES* result = mysql_stmt_result_metadata(stmt);
        if (!result) {
            cerr << "mysql_stmt_result_metadata() failed: " << mysql_stmt_error(stmt) << endl;
            mysql_stmt_close(stmt);
            return;
        }

        int numFields = mysql_num_fields(result);
        MYSQL_FIELD* fields = mysql_fetch_fields(result);

        vector<MYSQL_BIND> bind(numFields);
        vector<char*> buffers(numFields);
        vector<unsigned long> lengths(numFields);
        for (int i = 0; i < numFields; i++) {
            bind[i].buffer_type = fields[i].type;
            switch (fields[i].type) {
            case MYSQL_TYPE_LONG:
                bind[i].buffer = new int;
                bind[i].buffer_length = sizeof(int);
                break;
            case MYSQL_TYPE_STRING:
            case MYSQL_TYPE_VAR_STRING:
                bind[i].buffer = new char[fields[i].length + 1];
                bind[i].buffer_length = static_cast<unsigned long>(fields[i].length + 1);
                break;
            case MYSQL_TYPE_BLOB:
                bind[i].buffer = new char[fields[i].length + 1];
                bind[i].buffer_length = static_cast<unsigned long>(fields[i].length + 1);
                break;
            default:
                cerr << "Unsupported column type" << endl;
                mysql_free_result(result);
                mysql_stmt_close(stmt);
                return;
            }
            bind[i].length = &lengths[i];
            bind[i].is_null = 0;
        }

        if (mysql_stmt_bind_result(stmt, bind.data())) {
            cerr << "mysql_stmt_bind_result() failed: " << mysql_stmt_error(stmt) << endl;
            mysql_free_result(result);
            mysql_stmt_close(stmt);
            return;
        }

        cout << "Displaying All Buses:\n";
        while (mysql_stmt_fetch(stmt) == 0) {
            cout << "----------------------------------------" << endl;
            for (int i = 0; i < numFields; i++) {
                cout << fields[i].name << ": ";
                switch (fields[i].type) {
                case MYSQL_TYPE_LONG:
                    cout << *reinterpret_cast<int*>(bind[i].buffer) << endl;
                    break;
                case MYSQL_TYPE_STRING:
                case MYSQL_TYPE_VAR_STRING:
                case MYSQL_TYPE_BLOB:
                    cout << reinterpret_cast<char*>(bind[i].buffer) << endl;
                    break;
                default:
                    cout << "Unsupported Type" << endl;
                    break;
                }
            }
            cout << "----------------------------------------" << endl;
        }

        for (int i = 0; i < numFields; i++) {
            delete[] static_cast<char*>(bind[i].buffer);
        }

        mysql_free_result(result);
        mysql_stmt_close(stmt);
    }

};

#endif