#pragma once

#include <iostream>
#include <string>
#include <mysql.h>
#include "Person.h"
#include "BinarySearchTree.h"
using namespace std;

class admin :
    public person
{
private:
	int admin_id;
	static binary_search_tree<identifiers> admin_identifiers;
	
public:
	admin();
	admin(int admin_id, string cnic, string name, string email, string password, string phone, string address);
	void set_admin_id(int admin_id);
	int get_admin_id();
	static void import_admin_identifiers(MYSQL* conn); 
	bool login_admin(MYSQL* conn);
	void edit_profile(MYSQL* conn);
};

