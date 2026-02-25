#pragma once

#include <iostream>
#include <string>
#include <mysql.h>
#include "Person.h"
#include "BinarySearchTree.h"
#include "Input Validation.h"
using namespace std;

class user :
    public person
{
private:
	int user_id;
	static binary_search_tree<identifiers> user_identifiers;

public:
	user();
	user(int user_id, string cnic, string name, string email, string password, string phone, string address);
	void set_user_id(int user_id);
	int get_user_id();
	void register_user(MYSQL* conn);
	bool login_user(MYSQL* conn);
	void view_profile(MYSQL* conn);
	static void import_user_identifiers(MYSQL* conn);
	void edit_profile(MYSQL* conn);
	void view_profile(MYSQL* conn, int admin_id);
};


