// ClientManagementApplication_Enhanced.cpp
// CS-499 Module 5: Database Enhancement
// Client Management Application

#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <sqlite3.h>

using namespace std;

// ORIGINAL CODE IMPROVED:
// I created a Customer class to keep each customer's
// name and service number together instead of using separate variables.
class Customer {
public:
    string name;
    int serviceNumber;

    // Constructor makes it easier to create customer records.
    Customer(string customerName, int number) {
        name = customerName;
        serviceNumber = number;
    }
};

// MODULE 5 UPDATE:
// Database connection used to save customer information.
sqlite3* db = nullptr;

// MODULE 4-2 ENHANCEMENT:
// I used a vector to store all customer records together.
vector<Customer> customers;

// ORIGINAL CODE:
// Validate numeric input and recover from invalid input.
int ReadInteger(const string& prompt, int minimum, int maximum) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value && value >= minimum && value <= maximum) {
            return value;
        }

        cout << "Invalid input. Please enter a number from "
            << minimum << " to " << maximum << "." << endl;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// ORIGINAL CODE:
// Check user login information.
int CheckUserPermissionAccess() {
    string username;
    string password;

    cout << "Enter your username: ";
    cin >> username;

    cout << "Enter your password: ";
    cin >> password;

    // Demonstration credentials retained from the original program.
    // Hard-coded credentials should not be used in production software.
    const string demoUsername = "admin";
    const string demoPassword = "123";

    if (username == demoUsername && password == demoPassword) {
        return 1;
    }

    return 0;
}

// MODULE 5 UPDATE:
// Create the SQLite database and customer table.
bool InitializeDatabase() {
    int result = sqlite3_open("customers.db", &db);

    if (result != SQLITE_OK) {
        cout << "Unable to open database." << endl;
        return false;
    }

    const char* sql =
        "CREATE TABLE IF NOT EXISTS customers ("
        "name TEXT PRIMARY KEY,"
        "serviceNumber INTEGER NOT NULL);";

    char* errorMessage = nullptr;

    result = sqlite3_exec(db, sql, nullptr, nullptr, &errorMessage);

    if (result != SQLITE_OK) {
        cout << "Database error: " << errorMessage << endl;
        sqlite3_free(errorMessage);
        return false;
    }

    return true;
}

// MODULE 5 UPDATE:
// Add the original customer records if the database is empty.
bool AddDefaultCustomers() {
    const char* sql = "SELECT COUNT(*) FROM customers;";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        return false;
    }

    int count = 0;

    if (sqlite3_step(statement) == SQLITE_ROW) {
        count = sqlite3_column_int(statement, 0);
    }

    sqlite3_finalize(statement);

    if (count > 0) {
        return true;
    }

    const char* insertSQL =
        "INSERT INTO customers (name, serviceNumber) VALUES (?, ?);";

    if (sqlite3_prepare_v2(db, insertSQL, -1,
        &statement, nullptr) != SQLITE_OK) {
        return false;
    }

    vector<Customer> defaultCustomers = {
        Customer("Customer 1", 100),
        Customer("Customer 2", 200),
        Customer("Customer 3", 300),
        Customer("Customer 4", 400),
        Customer("Customer 5", 500)
    };

    for (const Customer& customer : defaultCustomers) {
        sqlite3_bind_text(statement, 1,
            customer.name.c_str(), -1, SQLITE_TRANSIENT);

        sqlite3_bind_int(statement, 2, customer.serviceNumber);

        if (sqlite3_step(statement) != SQLITE_DONE) {
            sqlite3_finalize(statement);
            return false;
        }

        sqlite3_reset(statement);
        sqlite3_clear_bindings(statement);
    }

    sqlite3_finalize(statement);

    return true;
}

// MODULE 5 UPDATE:
// Load customer information from the database into the vector.
bool LoadCustomers() {
    customers.clear();

    const char* sql =
        "SELECT name, serviceNumber FROM customers;";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        return false;
    }

    while (sqlite3_step(statement) == SQLITE_ROW) {
        const unsigned char* nameText = sqlite3_column_text(statement, 0);

        string name = nameText
            ? reinterpret_cast<const char*>(nameText)
            : "";

        int number = sqlite3_column_int(statement, 1);

        customers.push_back(Customer(name, number));
    }

    sqlite3_finalize(statement);

    return true;
}

// ORIGINAL FUNCTION IMPROVED:
// Display all customer information stored in the vector.
void DisplayInfo() {
    cout << "\nCustomer Information" << endl;

    for (const Customer& customer : customers) {
        cout << customer.name << ": "
            << customer.serviceNumber << endl;
    }
}

// ORIGINAL FUNCTION IMPROVED:
// Allow users to change customer information.
void ChangeCustomerChoice() {

    // MODULE 4-2 ENHANCEMENT:
    // Check whether customer records exist before allowing updates.
    if (customers.empty()) {
        cout << "No customer records available." << endl;
        return;
    }

    int changechoice = ReadInteger(
        "Which customer do you want to change (1-" +
        to_string(customers.size()) + ")? ",
        1, static_cast<int>(customers.size()));

    int newservice = ReadInteger(
        "Enter the new service number (0 or greater): ",
        0, numeric_limits<int>::max());

    // MODULE 5 UPDATE:
    // Save the updated service number to the SQLite database.
    Customer& customer = customers[changechoice - 1];

    const char* sql =
        "UPDATE customers SET serviceNumber = ? WHERE name = ?;";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        cout << "Unable to update database." << endl;
        return;
    }

    sqlite3_bind_int(statement, 1, newservice);

    sqlite3_bind_text(statement, 2,
        customer.name.c_str(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(statement) == SQLITE_DONE) {
        customer.serviceNumber = newservice;
        cout << "Customer information updated and saved." << endl;
    }
    else {
        cout << "Unable to save customer information." << endl;
    }

    sqlite3_finalize(statement);
}

// MODULE 4-2 ENHANCEMENT:
// I added this function to allow users to search for customers
// by entering their name.
void SearchCustomer() {
    string searchName;

    cout << "Enter the customer name to search: ";

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    getline(cin, searchName);

    bool found = false;

    for (const Customer& customer : customers) {

        if (customer.name == searchName) {
            cout << "\nCustomer found!" << endl;
            cout << customer.name << ": "
                << customer.serviceNumber << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Customer not found." << endl;
    }
}

// ORIGINAL MAIN FUNCTION:
// The original login and menu structure are retained.
int main() {

    cout << "Created by Student - Client Management Application"
        << endl;

    // ORIGINAL CODE:
    // Limit consecutive login attempts.
    const int MAX_LOGIN_ATTEMPTS = 3;
    bool authenticated = false;

    for (int attempt = 1; attempt <= MAX_LOGIN_ATTEMPTS; ++attempt) {

        if (CheckUserPermissionAccess() == 1) {
            authenticated = true;
            break;
        }

        cout << "Access denied." << endl;

        if (attempt < MAX_LOGIN_ATTEMPTS) {
            cout << "Attempts remaining: "
                << MAX_LOGIN_ATTEMPTS - attempt << endl;
        }
    }

    if (!authenticated) {
        cout << "Maximum login attempts reached. Exiting."
            << endl;
        return 1;
    }

    // MODULE 5 UPDATE:
    // Connect to the SQLite database.
    if (!InitializeDatabase()) {
        if (db != nullptr) {
            sqlite3_close(db);
        }
        return 1;
    }

    // MODULE 5 UPDATE:
    // Add original customers if the database does not have records.
    if (!AddDefaultCustomers()) {
        cout << "Unable to add customer records." << endl;
        sqlite3_close(db);
        return 1;
    }

    // MODULE 5 UPDATE:
    // Load saved customer information when the program starts.
    if (!LoadCustomers()) {
        cout << "Unable to load customer information." << endl;
        sqlite3_close(db);
        return 1;
    }

    int choice;

    do {
        cout << "\nClient Management Menu" << endl;
        cout << "1. Display customer information" << endl;
        cout << "2. Change customer information" << endl;
        cout << "3. Exit" << endl;
        cout << "4. Search for a customer" << endl;

        choice = ReadInteger("Enter your choice: ", 1, 4);

        if (choice == 1) {
            DisplayInfo();
        }
        else if (choice == 2) {
            ChangeCustomerChoice();
        }
        else if (choice == 4) {
            SearchCustomer();
        }

    } while (choice != 3);

    cout << "Goodbye!" << endl;

    // MODULE 5 UPDATE:
    // Close the database connection when the program exits.
    sqlite3_close(db);

    return 0;
}
