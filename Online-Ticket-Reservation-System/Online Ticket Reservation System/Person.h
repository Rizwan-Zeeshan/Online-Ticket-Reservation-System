#pragma once

#include <iostream>
#include <string> 
using namespace std;

class person
{
protected:
	string cnic;
	string name;
	string email;
	string password;
	string phone;
	string address;

public:
	person();
	person(string cnic, string name, string email, string password, string phone, string address);
	void set_cnic(string cnic);
	string get_cnic();
	void set_name(string name);
	string get_name();
	void set_email(string email);
	string get_email();
	void set_password(string password);
	string get_password();
	void set_phone(string phone);
	string get_phone();
	void set_address(string address);
	string get_address();

};

// will be used to import data at the start for users and admins
struct identifiers {
	int id = 0;
	string cnic = "";
	string name = "";

	bool operator<(const identifiers& rhs) const {
		return id < rhs.id;
	}
	
	bool operator>(const identifiers& rhs) const {
		return id > rhs.id;
	}

	bool operator==(const identifiers& rhs) const {
		return id == rhs.id;
	}

	bool operator!=(const identifiers& rhs) const {
		return id != rhs.id;
	}
};