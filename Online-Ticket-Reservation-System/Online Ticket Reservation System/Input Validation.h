#pragma once
#include <iostream>
#include <string>
#include <time.h>
using namespace std;

int get_valid_int_input(const string& s);
string get_valid_string_input(const string& s, bool clear_buffer = true);
bool is_number(const string& s);
string get_current_date();