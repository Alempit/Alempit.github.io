// ClientManagementApplication_Enhanced.cpp : This file contains the 'main' function. Program execution begins and ends there.
//


#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

// NEW: I created a Customer class to keep each customer's
// name and service number together instead of using separate variables.
class Customer {
public:
    string name;
    int serviceNumber;

    // NEW: This constructor makes it easier to create customer records.
    Customer(string customerName, int number) {
        name = customerName;
        serviceNumber = number;
    }
};

// FIX: Validate numeric input and recover from invalid input.
int ReadInteger(const string& prompt, int minimum, int maximum) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value && value >= minimum && value <= maximum) {
            return value;
        }

        cout << "Invalid input. Please enter a number from "
            << minimum << " to " << maximum << "." << endl;

        // Clear the failed input state and discard invalid input.
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int CheckUserPermissionAccess() {
    // FIX: Credentials are local instead of global.
    string username;
    string password;

    cout << "Enter your username: ";
    cin >> username;

    cout << "Enter your password: ";
    cin >> password;

    // IDENTIFIED VULNERABILITY:
    // Hard-coded credentials are unsafe for production.
    // This demonstration still uses fixed credentials.
    // FIX REQUIRED OUTSIDE THIS DEMO:
    // Use a secure authentication service and password hashing.
    const string demoUsername = "admin";
    const string demoPassword = "123";

    // FIX: Verify both the username and password.
    if (username == demoUsername && password == demoPassword) {
        return 1;
    }

    return 0;
}

// NEW: I used a vector to store all customer records.
// This makes it easier to manage customers without creating
// separate variables for every customer.
vector<Customer> customers = {
    Customer("Customer 1", 100),
    Customer("Customer 2", 200),
    Customer("Customer 3", 300),
    Customer("Customer 4", 400),
    Customer("Customer 5", 500)
};

void DisplayInfo() {
    // IDENTIFIED VULNERABILITY:
    // All customer records are displayed without record-level
    // authorization. Production code must check user permissions.

    cout << "\nCustomer Information" << endl;

    // NEW: A for loop displays each customer stored in the vector.
    // This replaces the original separate cout statements.
    for (const Customer& customer : customers) {
        cout << customer.name << ": "
            << customer.serviceNumber << endl;
    }
}

void ChangeCustomerChoice() {
    // FIX: Validate the customer selection before using it.
    int changechoice = ReadInteger(
        "Which customer do you want to change (1-5)? ", 1, 5);

    // FIX: Reject negative service numbers and nonnumeric input.
    // The permitted range should be replaced with the real
    // business rules for service numbers.
    int newservice = ReadInteger(
        "Enter the new service number (0 or greater): ",
        0, numeric_limits<int>::max());

    // IDENTIFIED VULNERABILITY:
    // The original code allowed record changes without additional
    // authorization. Production code should check permissions here.

    // NEW: The vector makes it possible to update a customer
    // by using their position in the customer list.
    customers[changechoice - 1].serviceNumber = newservice;

    cout << "Customer information updated." << endl;
}

// NEW: I added this function so users can search for a customer
// by entering their name instead of looking through every record.
void SearchCustomer() {
    string searchName;

    cout << "Enter the customer name to search: ";

    // Clear any leftover input before reading the customer's name.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    getline(cin, searchName);

    bool found = false;

    // NEW: Loop through the vector to check each customer.
    for (const Customer& customer : customers) {

        // Check whether the entered name matches a customer.
        if (customer.name == searchName) {
            cout << "\nCustomer found!" << endl;
            cout << customer.name << ": "
                << customer.serviceNumber << endl;

            found = true;
            break;
        }
    }

    // Display a message if the customer is not in the vector.
    if (!found) {
        cout << "Customer not found." << endl;
    }
}

int main() {
    cout << "Created by Student - Client Management Application"
        << endl;

    // FIX: Limit consecutive login attempts to reduce
    // the opportunity for repeated password guessing.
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

    int choice;

    do {
        cout << "\nClient Management Menu" << endl;
        cout << "1. Display customer information" << endl;
        cout << "2. Change customer information" << endl;
        cout << "3. Exit" << endl;

        // NEW: Added a fourth menu option for customer searching.
        cout << "4. Search for a customer" << endl;

        // FIX: Validate menu input and recover from invalid input.
        choice = ReadInteger("Enter your choice: ", 1, 4);

        if (choice == 1) {
            DisplayInfo();
        }
        else if (choice == 2) {
            ChangeCustomerChoice();
        }
        else if (choice == 4) {
            // NEW: Call the search function when option 4 is selected.
            SearchCustomer();
        }

    } while (choice != 3);

    cout << "Goodbye!" << endl;
    return 0;
}
