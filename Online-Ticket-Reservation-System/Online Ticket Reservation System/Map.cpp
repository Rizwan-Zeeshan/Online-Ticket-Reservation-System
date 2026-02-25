#include "Map.h"

void routes_map::import_cities(MYSQL* conn)
{
    MYSQL_RES* res;
    MYSQL_ROW row;

    string query = "SELECT id, name FROM cities";
    if (mysql_query(conn, query.c_str())) {
        cerr << "MySQL query error: " << mysql_error(conn) << endl;
    }
    else {
        res = mysql_store_result(conn);
        if (res == nullptr) {
            cerr << "MySQL store result error: " << mysql_error(conn) << endl;
            return;
        }
        while ((row = mysql_fetch_row(res)) != nullptr) {
            g_node<city> n;
            n.data.city_id = atoi(row[0]);
            n.data.name = row[1];
            g.add_node(n);
        }
        mysql_free_result(res);
    }
}

void routes_map::import_routes(MYSQL* conn)
{
    MYSQL_RES* res;
    MYSQL_ROW row;

    string query = "SELECT city1_id, city2_id, distance FROM routes";
    if (mysql_query(conn, query.c_str())) {
        cerr << "MySQL query error: " << mysql_error(conn) << endl;
    }
    else {
        res = mysql_store_result(conn);
        if (res == nullptr) {
            cerr << "MySQL store result error: " << mysql_error(conn) << endl;
            return;
        }
        while ((row = mysql_fetch_row(res)) != nullptr) {
            g.add_edge_by_id(atoi(row[0]) - 1, atoi(row[1]) - 1, atoi(row[2]));
        }
        mysql_free_result(res);
    }
}
