
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <sqlite3.h>

using namespace std;

// CS-499 Client Management Application
// Module 3: Software Design and Engineering
// Module 4: Algorithms and Data Structures
// Module 5: Database Enhancement

// CUSTOMER CLASS
class Customer {
public:
    int customerID;
    string name;
    int serviceNumber;

    Customer(int id, const string& customerName, int number) {
        customerID = id;
        name = customerName;
        serviceNumber = number;
    }
};

// DATABASE AND CUSTOMER STORAGE
sqlite3* db = nullptr;
vector<Customer> customers;

// DATABASE ERROR HANDLING
void DisplayDatabaseError(const string& operation) {
    cout << operation << " failed: "
        << (db != nullptr ? sqlite3_errmsg(db) : "Database unavailable")
        << endl;
}

bool ExecuteSQL(const char* sql) {
    char* errorMessage = nullptr;

    int result = sqlite3_exec(db, sql, nullptr, nullptr, &errorMessage);

    if (result != SQLITE_OK) {
        cout << "Database error: "
            << (errorMessage != nullptr ? errorMessage : "Unknown error")
            << endl;

        sqlite3_free(errorMessage);
        return false;
    }

    return true;
}

// INPUT VALIDATION
int ReadInteger(const string& prompt, int minimum, int maximum) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value && value >= minimum && value <= maximum) {
            return value;
        }

        if (cin.eof()) {
            cout << "\nInput ended. Exiting application." << endl;
            exit(1);
        }

        cout << "Invalid input. Please enter a number from "
            << minimum << " to " << maximum << "." << endl;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string ReadText(const string& prompt) {
    string value;

    cout << prompt;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, value);

    return value;
}

string ToLowerCase(const string& value) {
    string result = value;

    transform(result.begin(), result.end(), result.begin(),
        [](unsigned char character) {
            return static_cast<char>(tolower(character));
        });

    return result;
}

// USER AUTHENTICATION
int CheckUserPermissionAccess() {
    string username;
    string password;

    cout << "Enter your username: ";
    cin >> username;

    cout << "Enter your password: ";
    cin >> password;

    // Demonstration credentials only.
    // Production applications require secure authentication
    // and properly hashed passwords.

    const string demoUsername = "admin";
    const string demoPassword = "123";

    if (username == demoUsername && password == demoPassword) {
        return 1;
    }

    return 0;
}

// DATABASE INITIALIZATION
bool CustomerTableExists() {
    const char* sql =
        "SELECT name FROM sqlite_master "
        "WHERE type = 'table' AND name = 'customers';";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
        &statement, nullptr) != SQLITE_OK) {
        DisplayDatabaseError("Checking customer table");
        return false;
    }

    bool exists = sqlite3_step(statement) == SQLITE_ROW;

    sqlite3_finalize(statement);

    return exists;
}

bool CustomerColumnExists(const string& columnName) {
    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, "PRAGMA table_info(customers);",
        -1, &statement, nullptr) != SQLITE_OK) {
        DisplayDatabaseError("Checking database columns");
        return false;
    }

    bool found = false;

    while (sqlite3_step(statement) == SQLITE_ROW) {
        const unsigned char* column =
            sqlite3_column_text(statement, 1);

        if (column != nullptr &&
            columnName == reinterpret_cast<const char*>(column)) {
            found = true;
            break;
        }
    }

    sqlite3_finalize(statement);

    return found;
}

bool CreateCustomerTable() {
    const char* sql =
        "CREATE TABLE IF NOT EXISTS customers ("
        "customerID INTEGER PRIMARY KEY AUTOINCREMENT,"
        "name TEXT NOT NULL,"
        "serviceNumber INTEGER NOT NULL CHECK(serviceNumber >= 0)"
        ");";

    return ExecuteSQL(sql);
}

// DATABASE MIGRATION
// Preserves existing records when moving from the original
// name-primary-key database structure to unique customer IDs.

bool MigrateCustomerTable() {
    if (!CustomerTableExists()) {
        return CreateCustomerTable();
    }

    if (CustomerColumnExists("customerID")) {
        return true;
    }

    cout << "Updating existing customer database structure..."
        << endl;

    if (!CustomerColumnExists("name") ||
        !CustomerColumnExists("serviceNumber")) {
        cout << "Unsupported existing database structure." << endl;
        return false;
    }

    if (!ExecuteSQL("BEGIN TRANSACTION;")) {
        return false;
    }

    bool success = ExecuteSQL(
        "ALTER TABLE customers RENAME TO customers_legacy;");

    if (success) {
        success = CreateCustomerTable();
    }

    if (success) {
        success = ExecuteSQL(
            "INSERT INTO customers (name, serviceNumber) "
            "SELECT name, serviceNumber FROM customers_legacy;");
    }

    if (success) {
        success = ExecuteSQL("DROP TABLE customers_legacy;");
    }

    if (success) {
        success = ExecuteSQL("COMMIT;");
    }

    if (!success) {
        ExecuteSQL("ROLLBACK;");
        cout << "Database migration was unsuccessful." << endl;
        return false;
    }

    cout << "Database migration completed successfully." << endl;

    return true;
}

bool InitializeDatabase() {
    int result = sqlite3_open("customers.db", &db);

    if (result != SQLITE_OK) {
        DisplayDatabaseError("Opening database");
        return false;
    }

    sqlite3_busy_timeout(db, 5000);

    return MigrateCustomerTable();
}

// ADD DEFAULT CUSTOMERS
bool AddDefaultCustomers() {
    const char* countSQL = "SELECT COUNT(*) FROM customers;";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, countSQL, -1,
        &statement, nullptr) != SQLITE_OK) {
        DisplayDatabaseError("Checking customer records");
        return false;
    }

    int count = 0;

    if (sqlite3_step(statement) == SQLITE_ROW) {
        count = sqlite3_column_int(statement, 0);
    }
    else {
        sqlite3_finalize(statement);
        DisplayDatabaseError("Reading customer count");
        return false;
    }

    sqlite3_finalize(statement);

    if (count > 0) {
        return true;
    }

    if (!ExecuteSQL("BEGIN TRANSACTION;")) {
        return false;
    }

    const char* insertSQL =
        "INSERT INTO customers (name, serviceNumber) VALUES (?, ?);";

    if (sqlite3_prepare_v2(db, insertSQL, -1,
        &statement, nullptr) != SQLITE_OK) {
        DisplayDatabaseError("Preparing customer insertion");
        ExecuteSQL("ROLLBACK;");
        return false;
    }

    vector<Customer> defaultCustomers = {
        Customer(0, "Customer 1", 100),
        Customer(0, "Customer 2", 200),
        Customer(0, "Customer 3", 300),
        Customer(0, "Customer 4", 400),
        Customer(0, "Customer 5", 500)
    };

    bool success = true;

    for (const Customer& customer : defaultCustomers) {
        sqlite3_bind_text(statement, 1,
            customer.name.c_str(), -1, SQLITE_TRANSIENT);

        sqlite3_bind_int(statement, 2, customer.serviceNumber);

        if (sqlite3_step(statement) != SQLITE_DONE) {
            DisplayDatabaseError("Inserting default customer");
            success = false;
            break;
        }

        sqlite3_reset(statement);
        sqlite3_clear_bindings(statement);
    }

    sqlite3_finalize(statement);

    if (success) {
        success = ExecuteSQL("COMMIT;");
    }

    if (!success) {
        ExecuteSQL("ROLLBACK;");
        return false;
    }

    return true;
}

// LOAD CUSTOMER RECORDS
bool LoadCustomers() {
    customers.clear();

    const char* sql =
        "SELECT customerID, name, serviceNumber "
        "FROM customers ORDER BY customerID;";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
        &statement, nullptr) != SQLITE_OK) {
        DisplayDatabaseError("Loading customers");
        return false;
    }

    int result;

    while ((result = sqlite3_step(statement)) == SQLITE_ROW) {
        int id = sqlite3_column_int(statement, 0);

        const unsigned char* nameText =
            sqlite3_column_text(statement, 1);

        string name = nameText != nullptr
            ? reinterpret_cast<const char*>(nameText)
            : "";

        int number = sqlite3_column_int(statement, 2);

        customers.push_back(Customer(id, name, number));
    }

    sqlite3_finalize(statement);

    if (result != SQLITE_DONE) {
        DisplayDatabaseError("Reading customer records");
        customers.clear();
        return false;
    }

    return true;
}

// DISPLAY CUSTOMER INFORMATION
void DisplayInfo() {
    cout << "\nCustomer Information" << endl;
    cout << "--------------------" << endl;

    if (customers.empty()) {
        cout << "No customer records available." << endl;
        return;
    }

    for (const Customer& customer : customers) {
        cout << "ID: " << customer.customerID
            << " | Name: " << customer.name
            << " | Service Number: " << customer.serviceNumber
            << endl;
    }
}

// ADD NEW CUSTOMER
void AddCustomer() {
    string name = ReadText("Enter the customer name: ");

    if (name.empty()) {
        cout << "Customer name cannot be empty." << endl;
        return;
    }

    int serviceNumber = ReadInteger(
        "Enter the service number (0 or greater): ",
        0, numeric_limits<int>::max());

    const char* sql =
        "INSERT INTO customers (name, serviceNumber) VALUES (?, ?);";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
        &statement, nullptr) != SQLITE_OK) {
        DisplayDatabaseError("Preparing new customer");
        return;
    }

    sqlite3_bind_text(statement, 1,
        name.c_str(), -1, SQLITE_TRANSIENT);

    sqlite3_bind_int(statement, 2, serviceNumber);

    int result = sqlite3_step(statement);

    sqlite3_finalize(statement);

    if (result == SQLITE_DONE) {
        cout << "Customer added successfully." << endl;

        if (!LoadCustomers()) {
            cout << "Warning: Customer was saved, but "
                << "the customer list could not be refreshed."
                << endl;
        }
    }
    else {
        DisplayDatabaseError("Adding customer");
    }
}

// UPDATE CUSTOMER INFORMATION
void ChangeCustomerChoice() {
    if (customers.empty()) {
        cout << "No customer records available." << endl;
        return;
    }

    DisplayInfo();

    int selection = ReadInteger(
        "\nWhich customer do you want to change (1-" +
        to_string(customers.size()) + ")? ",
        1, static_cast<int>(customers.size()));

    int newService = ReadInteger(
        "Enter the new service number (0 or greater): ",
        0, numeric_limits<int>::max());

    Customer& customer = customers[selection - 1];

    const char* sql =
        "UPDATE customers SET serviceNumber = ? "
        "WHERE customerID = ?;";

    sqlite3_stmt* statement = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1,
        &statement, nullptr) != SQLITE_OK) {
        DisplayDatabaseError("Preparing customer update");
        return;
    }

    sqlite3_bind_int(statement, 1, newService);
    sqlite3_bind_int(statement, 2, customer.customerID);

    int result = sqlite3_step(statement);
    int changes = sqlite3_changes(db);

    sqlite3_finalize(statement);

    if (result == SQLITE_DONE && changes > 0) {
        customer.serviceNumber = newService;
        cout << "Customer information updated and saved." << endl;
    }
    else if (result == SQLITE_DONE) {
        cout << "No customer record was changed." << endl;
    }
    else {
        DisplayDatabaseError("Updating customer");
    }
}

// SEARCH CUSTOMER
void SearchCustomer() {
    if (customers.empty()) {
        cout << "No customer records available." << endl;
        return;
    }

    string searchName = ReadText(
        "Enter the customer name to search: ");

    if (searchName.empty()) {
        cout << "Please enter a customer name." << endl;
        return;
    }

    bool found = false;
    string searchValue = ToLowerCase(searchName);

    for (const Customer& customer : customers) {
        if (ToLowerCase(customer.name) == searchValue) {
            cout << "\nCustomer found!" << endl;
            cout << "ID: " << customer.customerID << endl;
            cout << "Name: " << customer.name << endl;
            cout << "Service Number: "
                << customer.serviceNumber << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "Customer not found." << endl;
    }
}

// MAIN APPLICATION
int main() {
    cout << "Created by Student - Client Management Application"
        << endl;

    const int MAX_LOGIN_ATTEMPTS = 3;
    bool authenticated = false;

    // Limit consecutive login attempts.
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

    // Connect to SQLite.
    if (!InitializeDatabase()) {
        if (db != nullptr) {
            sqlite3_close(db);
            db = nullptr;
        }

        return 1;
    }

    // Add default records if the database is empty.
    if (!AddDefaultCustomers()) {
        cout << "Unable to initialize customer records." << endl;
        sqlite3_close(db);
        db = nullptr;
        return 1;
    }

    // Load saved customer information.
    if (!LoadCustomers()) {
        cout << "Unable to load customer information." << endl;
        sqlite3_close(db);
        db = nullptr;
        return 1;
    }

    int choice;

    do {
        cout << "\nClient Management Menu" << endl;
        cout << "1. Display customer information" << endl;
        cout << "2. Change customer information" << endl;
        cout << "3. Exit" << endl;
        cout << "4. Search for a customer" << endl;
        cout << "5. Add a new customer" << endl;

        choice = ReadInteger("Enter your choice: ", 1, 5);

        if (choice == 1) {
            DisplayInfo();
        }
        else if (choice == 2) {
            ChangeCustomerChoice();
        }
        else if (choice == 4) {
            SearchCustomer();
        }
        else if (choice == 5) {
            AddCustomer();
        }

    } while (choice != 3);

    cout << "Goodbye!" << endl;

    // Close the database connection.
    if (db != nullptr) {
        int result = sqlite3_close(db);

        if (result != SQLITE_OK) {
            cout << "Warning: Unable to close database cleanly."
                << endl;
        }

        db = nullptr;
    }

    return 0;
}
