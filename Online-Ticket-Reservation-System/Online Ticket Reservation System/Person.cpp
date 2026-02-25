#include "Person.h"

person::person()
{
	cnic = "";
	name = "";
	email = "";
	password = "";
	phone = "";
	address = "";
}

person::person(string cnic, string name, string email, string password, string phone, string address)
{
	this->cnic = cnic;
	this->name = name;
	this->email = email;
	this->password = password;
	this->phone = phone;
	this->address = address;
}

void person::set_cnic(string cnic)
{
	this->cnic = cnic;
}

string person::get_cnic()
{
	return cnic;
}

void person::set_name(string name)
{
	this->name = name;
}

string person::get_name()
{
	return name;
}

void person::set_email(string email)
{
	this->email = email;
}

string person::get_email()
{
	return email;
}

void person::set_password(string password)
{
	this->password = password;
}

string person::get_password()
{
	return password;
}

void person::set_phone(string phone)
{
	this->phone = phone;
}

string person::get_phone()
{
	return phone;
}

void person::set_address(string address)
{
	this->address = address;
}

string person::get_address()
{
	return address;
}