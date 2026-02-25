#include "Input Validation.h"

int get_valid_int_input(const string& s) {
	cout << s;
	int input;
	while (true) {
		cin >> input;

		if (cin.fail()) {
			cin.clear();
			cin.ignore(10000, '\n');
			cout << "Invalid input. " << s;
		}
		else {
			return input;
		}
	}
}

string get_valid_string_input(const string& s, bool clear_buffer) {
	cout << s;
	string input;
	if (clear_buffer)
	{
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
	getline(cin, input);
	return input;
}

// function to check if the string is a number
bool is_number(const string& s)
{
	if (s.empty()) return false;
	for (char c : s) {
		if (!isdigit(c)) return false;
	}
	return true;
}

string get_current_date()
{
    time_t now = time(0);
    tm ltm;
    localtime_s(&ltm, &now);
	string date = to_string(1900 + ltm.tm_year) + "-" + (ltm.tm_mon + 1 < 10 ? "0" : "") + to_string(1 + ltm.tm_mon) + "-" + (ltm.tm_mday < 10 ? "0" : "") + to_string(ltm.tm_mday);
    return date;
}