#pragma once

#include <iostream>
#include <string>
#include <mysql.h>
#include "Graph.h"
#include "Input Validation.h"
using namespace std;

struct city {
	int city_id;
	string name;

	bool operator==(const city& c) const {
		return city_id == c.city_id;
	}

	bool operator!=(const city& c) const {
		return city_id != c.city_id;
	}

	bool operator<(const city& c) const {
		return city_id < c.city_id;
	}

	bool operator>(const city& c) const {
		return city_id > c.city_id;
	}

};




class routes_map
{
private:
	graph<city> g;
	
public:
	void import_cities(MYSQL* conn);
	void import_routes(MYSQL* conn);
	//void display_map();
			
};

