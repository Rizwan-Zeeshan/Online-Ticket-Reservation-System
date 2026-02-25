#include "User.h"

user::user() : person()
{
    user_id = 0;
}

user::user(int user_id, string cnic, string name, string email, string password, string phone, string address)
    : person(cnic, name, email, password, phone, address)
{
    this->user_id = user_id;
}

void user::set_user_id(int user_id)
{
    this->user_id = user_id;
}

int user::get_user_id()
{
    return user_id;
}

binary_search_tree<identifiers> user::user_identifiers;

void user::import_user_identifiers(MYSQL* conn)
{
    MYSQL_ROW row;
    MYSQL_RES* res;
    string query = "SELECT user_id, cnic, name FROM users";
    if (mysql_query(conn, query.c_str()))
    {
        cout << "Error: " << mysql_error(conn) << endl;
    }
    else
    {
        res = mysql_store_result(conn);
        while (row = mysql_fetch_row(res))
        {
            user_identifiers.insert({ atoi(row[0]), row[1], row[3] });
        }
        mysql_free_result(res);
    }
}

void user::register_user(MYSQL* conn)
{
    cnic = get_valid_string_input("Enter 13 digits CNIC without dashes: ");
    while (cnic.length() != 13 || !is_number(cnic))
    {
        cnic = get_valid_string_input("Invalid CNIC. Please enter 13 digits CNIC without dashes: ", false);
    }
    cnic = cnic.substr(0, 5) + "-" + cnic.substr(5, 7) + "-" + cnic.substr(12, 1);

    name = get_valid_string_input("Enter Name: ", false);
    while (name.length() > 30)
    {
        name = get_valid_string_input("Name is too long. Please enter a name with no more than 30 characters: ", false);
    }

    email = get_valid_string_input("Enter Email: ", false);
    while (email.length() > 35)
    {
        email = get_valid_string_input("Email is too long. Please enter an email with no more than 35 characters: ", false);
    }

    password = get_valid_string_input("Enter Password: ", false);
    while (password.length() > 20)
    {
        password = get_valid_string_input("Password is too long. Please enter a password with no more than 20 characters: ", false);
    }

    phone = get_valid_string_input("Enter Phone: ", false);
    while (phone.length() > 12 || !is_number(phone))
    {
        phone = get_valid_string_input("Phone number Invalid. Please enter a phone number with no more than 12 digits: ", false);
    }

    address = get_valid_string_input("Enter Address: ", false);
    while (address.length() > 50)
    {
        address = get_valid_string_input("Address is too long. Please enter an address with no more than 50 characters: ", false);
    }

    // first validate if a user with the same cnic already exists in database
    MYSQL_ROW row;
    MYSQL_RES* res;
    string query = "SELECT * FROM users WHERE cnic = '" + cnic + "'";
    if (mysql_query(conn, query.c_str()))
    {
        cout << "Error: " << mysql_error(conn) << endl;
    }
    else
    {
        res = mysql_store_result(conn);
        row = mysql_fetch_row(res);
        if (row != nullptr)
        {
            cout << "User with the same CNIC already exists." << endl;
            mysql_free_result(res);
            return;
        }
        mysql_free_result(res);
    }

    // insert user into database
    query = "INSERT INTO users (cnic, name, email, password, phone, address) VALUES ('" + cnic + "', '" + name + "', '" + email + "', '" + password + "', '" + phone + "', '" + address + "')";
    if (mysql_query(conn, query.c_str()))
    {
        cout << "Error Registering User: " << mysql_error(conn) << endl;
    }
    else
    {
        cout << "User Registered Successfully." << endl;
        // update the binary search tree of user_identifiers
        user_identifiers.insert({ user_id, cnic, name });
    }
}

bool user::login_user(MYSQL* conn)
{
    auto temp = user_identifiers.search({ user_id, "", "" });
    if (temp == nullptr)
    {
        return false;
    }
    else
    {
        MYSQL_ROW row;
        MYSQL_RES* res;
        string query = "SELECT password FROM users WHERE user_id = " + to_string(user_id);
        if (mysql_query(conn, query.c_str()))
        {
            cout << "Error: " << mysql_error(conn) << endl;
            return false;
        }
        res = mysql_store_result(conn);
        row = mysql_fetch_row(res);
        if (row[0] == password)
        {
            mysql_free_result(res);
            return true;
        }
        else
        {
            mysql_free_result(res);
            return false;
        }
    }
}

void user::view_profile(MYSQL* conn)
{
    MYSQL_ROW row;
    MYSQL_RES* res;
    string query = "SELECT cnic, name, email, phone, address FROM users WHERE user_id = " + to_string(user_id);
    if (mysql_query(conn, query.c_str()))
    {
        cout << "Error: " << mysql_error(conn) << endl;
        return;
    }
    res = mysql_store_result(conn);
    row = mysql_fetch_row(res);
    if (row)
    {
        cout << "CNIC: " << row[0] << endl;
        cout << "Name: " << row[1] << endl;
        cout << "Email: " << row[2] << endl;
        cout << "Phone: " << row[3] << endl;
        cout << "Address: " << row[4] << endl;
    }
    else
    {
        cout << "Error: User profile not found." << endl;
    }
    mysql_free_result(res);
}

void user::edit_profile(MYSQL* conn)
{
    string new_cnic = get_valid_string_input("Enter 13 digits CNIC without dashes (leave blank to keep current, type 'no' to skip): ");
    if (new_cnic == "no") new_cnic.clear();
    while (!new_cnic.empty() && (new_cnic.length() != 13 || !is_number(new_cnic)))
    {
        new_cnic = get_valid_string_input("Invalid CNIC. Please enter 13 digits CNIC without dashes (leave blank to skip): ", false);
        if (new_cnic == "no") new_cnic.clear();
    }
    if (!new_cnic.empty())
    {
        new_cnic = new_cnic.substr(0, 5) + "-" + new_cnic.substr(5, 7) + "-" + new_cnic.substr(12, 1);
    }

    string new_name = get_valid_string_input("Enter Name (leave blank to keep current, type 'no' to skip): ", false);
    if (new_name == "no") new_name.clear();
    while (!new_name.empty() && new_name.length() > 30)
    {
        new_name = get_valid_string_input("Name is too long. Please enter a name with no more than 30 characters (leave blank to skip): ", false);
        if (new_name == "no") new_name.clear();
    }

    string new_email = get_valid_string_input("Enter Email (leave blank to keep current, type 'no' to skip): ", false);
    if (new_email == "no") new_email.clear();
    while (!new_email.empty() && new_email.length() > 35)
    {
        new_email = get_valid_string_input("Email is too long. Please enter an email with no more than 35 characters (leave blank to skip): ", false);
        if (new_email == "no") new_email.clear();
    }

    string new_password = get_valid_string_input("Enter Password (leave blank to keep current, type 'no' to skip): ", false);
    if (new_password == "no") new_password.clear();
    while (!new_password.empty() && new_password.length() > 20)
    {
        new_password = get_valid_string_input("Password is too long. Please enter a password with no more than 20 characters (leave blank to skip): ", false);
        if (new_password == "no") new_password.clear();
    }

    string new_phone = get_valid_string_input("Enter Phone (leave blank to keep current, type 'no' to skip): ", false);
    if (new_phone == "no") new_phone.clear();
    while (!new_phone.empty() && (new_phone.length() > 12 || !is_number(new_phone)))
    {
        new_phone = get_valid_string_input("Phone number invalid. Please enter a phone number with no more than 12 digits (leave blank to skip): ", false);
        if (new_phone == "no") new_phone.clear();
    }

    string new_address = get_valid_string_input("Enter Address (leave blank to keep current, type 'no' to skip): ", false);
    if (new_address == "no") new_address.clear();
    while (!new_address.empty() && new_address.length() > 50)
    {
        new_address = get_valid_string_input("Address is too long. Please enter an address with no more than 50 characters (leave blank to skip): ", false);
        if (new_address == "no") new_address.clear();
    }

    string query = "UPDATE users SET ";
    bool first = true;

    if (!new_cnic.empty())
    {
        query += "cnic = '" + new_cnic + "'";
        first = false;
    }
    if (!new_name.empty())
    {
        if (!first) query += ", ";
        query += "name = '" + new_name + "'";
        first = false;
    }
    if (!new_email.empty())
    {
        if (!first) query += ", ";
        query += "email = '" + new_email + "'";
        first = false;
    }
    if (!new_password.empty())
    {
        if (!first) query += ", ";
        query += "password = '" + new_password + "'";
        first = false;
    }
    if (!new_phone.empty())
    {
        if (!first) query += ", ";
        query += "phone = '" + new_phone + "'";
        first = false;
    }
    if (!new_address.empty())
    {
        if (!first) query += ", ";
        query += "address = '" + new_address + "'";
    }

    // Check if any fields are being updated
    if (first)  // No updates were made
    {
        cout << "No updates were made. Exiting edit profile." << endl;
        return;
    }

    query += " WHERE user_id = " + to_string(user_id);

    if (mysql_query(conn, query.c_str()))
    {
        cout << "Error updating profile: " << mysql_error(conn) << endl;
    }
    else
    {
        cout << "Profile updated successfully." << endl;
    }
}




