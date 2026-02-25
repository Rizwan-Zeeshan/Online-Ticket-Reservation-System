#include <iostream>
#include <string>
#include <mysql.h>
#include "BinarySearchTree.h"
#include "User.h"
#include "Admin.h"
#include "Buses.h"
#include "Input Validation.h"
#include "Map.h"
#include "Ticket.h"
using namespace std;

string HOST = "localhost";
string USER = "root";
string PASSWORD = "Rizwan123"; 
string DATABASE = "ticketsystem";
routes_map ROUTES;

void center_text(const string& text, int console_width) {
	int padding = (console_width - text.length()) / 2; 
	if (padding > 0) {
		cout << string(padding, ' '); 
	}
	cout << text << endl; 
}

void display_name() {
	system("cls");
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	int console_width = 80; 
	if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
		console_width = csbi.dwSize.X;
	}

	center_text("_______________________________________________", console_width);
	center_text("|  _________________________________________  |", console_width);
	center_text("| |    __________     _____       _____     | |", console_width);
	center_text("| |   |____  ____|   |  __ \\     /  ___|    | |", console_width);
	center_text("| |       |  |       | |__) |    | (___     | |", console_width);
	center_text("| |       |  |       |  _  /      \\___ \\    | |", console_width);
	center_text("| |       |  |       | |\\ \\       ___)  |   | |", console_width);
	center_text("| |       |__|       |_| \\ \\     |_____/    | |", console_width);
	center_text("| |_________________________________________| |", console_width);
	center_text("|_____________________________________________|", console_width);
	cout << endl << endl;
	/*cout << " _____________________________________________" << endl;
	cout << "|  _________________________________________  |" << endl;
	cout << "| |    __________     _____       _____     | |" << endl;
	cout << "| |   |____  ____|   |  __ \\     /  ___|    | |" << endl;
	cout << "| |       |  |       | |__) |    | (___     | |" << endl;
	cout << "| |       |  |       |  _  /      \\___ \\    | |" << endl;
	cout << "| |       |  |       | |\\ \\       ___)  |   | |" << endl;
	cout << "| |       |__|       |_| \\ \\     |_____/    | |" << endl;
	cout << "| |_________________________________________| |" << endl;
	cout << "|_____________________________________________|" << endl;
	cout << endl << endl;*/
}

void import_data(MYSQL* conn) {
	user::import_user_identifiers(conn);
	admin::import_admin_identifiers(conn);
	ROUTES.import_cities(conn);
	ROUTES.import_routes(conn);
}

int main() {
	Bus s;
	MYSQL* conn;
	conn = mysql_init(0);
	conn = mysql_real_connect(conn, HOST.c_str(), USER.c_str(), PASSWORD.c_str(), DATABASE.c_str(), 3306, NULL, 0);
	if (!conn) {
		cout << "Connection failed:" << mysql_error(conn) << endl;
		return -1;
	}
	else {
		import_data(conn);
		int choice1 = -1, choice2 = -1;
		while (choice1 != 0)
		{
			system("cls");
			display_name();
			cout << "Enter 1 to Log In as User" << endl
				<< "Enter 2 to Register as New User" << endl
				<< "Enter 3 to Log In as Admin" << endl
				<< "Enter 0 to Exit" << endl;
			choice1 = get_valid_int_input("Enter your choice: ");
			while (choice1 < 0 || choice1 > 3)
			{
				system("cls");
				display_name();
				cout << "Invalid Choice Entered." << endl
					<< "Enter 1 to Log In as User" << endl
					<< "Enter 2 to Register as New User" << endl
					<< "Enter 3 to Log In as Admin" << endl
					<< "Enter 0 to Exit" << endl;
				choice1 = get_valid_int_input("Enter your choice: ");
			}
			if (choice1 == 1)
			{
				// log in as user
				system("cls");
				display_name();
				bool logged_in = false;
				user u;
				int id;
				string password;
				id = get_valid_int_input("Enter User ID: ");
				password = get_valid_string_input("Enter Password: ");
				u.set_user_id(id);
				u.set_password(password);
				if (!u.login_user(conn))
				{
					cout << "Invalid User ID or Password." << endl;
					system("pause");
				}
				else
				{
					logged_in = true;
					cout << "Logged In Successfully." << endl;
					system("pause");
					while (logged_in)
					{
						system("cls");
						display_name();
						cout<< "Enter 1 to View Profile" << endl
							<< "Enter 2 to Edit Profile" << endl
							<< "Enter 3 to Display Vehicles" << endl
							<< "Enter 4 to Book Ticket" << endl
							<< "Enter 5 to Cancel Ticket" << endl
							<< "Enter 6 to View Tickets" << endl
							<< "Enter 0 to Log Out" << endl;
						choice2 = get_valid_int_input("Enter your choice: ");
						while (choice2 < 0 || choice2 > 6)
						{
							system("cls");
							display_name();
							cout << "Enter 1 to View Profile" << endl
								<< "Enter 2 to Edit Profile" << endl
								<< "Enter 3 to Display Vehicles" << endl
								<< "Enter 4 to Book Ticket" << endl
								<< "Enter 5 to Cancel Ticket" << endl
								<< "Enter 6 to View  Book Tickets" << endl
								<< "Enter 0 to Log Out" << endl;
							choice2 = get_valid_int_input("Enter your choice: ");
						}
						
						if (choice2 == 1)
						{
							system("cls");
							display_name();
							u.view_profile(conn);
							system("pause");
						}
						else if (choice2 == 2)
						{
							system("cls");
							display_name();
							u.edit_profile(conn);
							system("pause");
						}
						else if (choice2 == 3)
						{
							system("cls");
							display_name();
							s.displayAllBuses(conn);
							system("pause");
						}
						else if (choice2 == 4)
						{
							system("cls");
							display_name();
							ticket t;
							t.bookTicket(conn, u.get_user_id());
							system("pause");
						}
						else if (choice2 == 5)
						{
							system("cls");
							display_name();
							ticket t;
							t.cancelTicket(conn);
							system("pause");
						}
			            if (choice2 == 6)
			            {
				           system("cls");
				           display_name();
				           ticket::viewBookedTickets(conn, u.get_user_id());
				           system("pause");
			            }
						else if (choice2 == 0)
						{
							logged_in = false;
							cout << "Logged Out Successfuly." << endl;
							system("pause");
						}
					}
				}
			}
			else if (choice1 == 2)
			{
				// register as new user
				system("cls");
				display_name();
				user u;
				u.register_user(conn);
				system("pause");
			}
			else if (choice1 == 3)
			{
				// log in as admin
				system("cls");
				display_name();
				bool logged_in = false;
				admin a;
				int id;
				string password;
				id = get_valid_int_input("Enter Admin ID: ");
				password = get_valid_string_input("Enter Password: ");
				a.set_admin_id(id);
				a.set_password(password);
				if (!a.login_admin(conn))
				{
					cout << "Invalid Admin ID or Password." << endl;
					system("pause");
				}
				else
				{
					logged_in = true;
					cout << "Logged In Successfully." << endl;
					system("pause");
					while (logged_in)
					{
						system("cls");
						display_name();
						cout << "Enter 1 to Edit Profile" << endl
							<< "Enter 2 to Add Vehicles" << endl
							<< "Enter 3 to Delete Vehicle" << endl
							<< "Enter 4 to Update Vehicle" << endl
							<< "Enter 5 to Display Vehicle" << endl
							<< "Enter 0 to Log Out" << endl;
						choice2 = get_valid_int_input("Enter your choice: ");
						while (choice2 < 0 || choice2 > 5)
						{
							system("cls");
							display_name();
							cout << "Invalid Choice Entered." << endl
								<< "Enter 1 to Edit Profile" << endl
								<< "Enter 2 to Add Vehicles" << endl
								<< "Enter 3 to Delete Vehicle" << endl
								<< "Enter 4 to Update Vehicle" << endl
								<< "Enter 5 to Display Vehicle" << endl
								<< "Enter 0 to Log Out" << endl;
							choice2 = get_valid_int_input("Enter your choice: ");
						}
						if (choice2 == 1)
						{
							system("cls");
							display_name();
							a.edit_profile(conn);
							system("pause");
						}
						else if (choice2 == 2)
						{
							system("cls");
							display_name();
							s.addBusToDatabase(conn);
							system("pause");
						}
						else if (choice2 == 3)
						{
							system("cls");
							display_name();
							s.deleteBus(conn);
							system("pause");
						}
						else if (choice2 == 4)
						{
							system("cls");
							display_name();
							s. updateBus(conn);
							system("pause");
						}
						else if (choice2 == 5)
						{
							system("cls");
							display_name();
							s.displayAllBuses(conn);
							system("pause");
						}
						else if (choice2 == 0)
						{
							logged_in = false;
							cout << "Logged Out Successfuly." << endl;
							system("pause");
						}
					}
				}
			}
			else if (choice1 == 0)
			{
				break;
			}
		}

		return 0;
	}
}

