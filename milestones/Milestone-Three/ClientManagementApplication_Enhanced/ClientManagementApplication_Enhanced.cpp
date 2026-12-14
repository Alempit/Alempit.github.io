// ClientManagementApplication_Enhanced.cpp : This file contains the 'main' function. Program execution begins and ends there.
// CS-499 Module 4-2: Algorithms and Data Structures
// Client Management Application

#include <iostream>
#include <string>
#include <vector>
#include <limits>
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

// MODULE 4-2 ENHANCEMENT:
// I used a vector to store all customer records together.
// This replaces the original approach of storing customer
// information in separate variables.
//
// A vector makes it easier to manage customer records and
// allows the program to grow when more customers are added.
vector<Customer> customers = {
    Customer("Customer 1", 100),
    Customer("Customer 2", 200),
    Customer("Customer 3", 300),
    Customer("Customer 4", 400),
    Customer("Customer 5", 500)
};

// ORIGINAL FUNCTION IMPROVED:
// Display all customer information stored in the vector.
void DisplayInfo() {
    cout << "\nCustomer Information" << endl;

    // MODULE 4-2 ENHANCEMENT:
    // A for loop goes through the vector and displays each record.
    // This replaces separate output statements for each customer.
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

    // MODULE 4-2 ENHANCEMENT:
    // Use the actual vector size instead of limiting the program
    // to five customers.
    int changechoice = ReadInteger(
        "Which customer do you want to change (1-" +
        to_string(customers.size()) + ")? ",
        1, static_cast<int>(customers.size()));

    int newservice = ReadInteger(
        "Enter the new service number (0 or greater): ",
        0, numeric_limits<int>::max());

    // MODULE 4-2 ENHANCEMENT:
    // Update the selected customer's information using the vector.
    customers[changechoice - 1].serviceNumber = newservice;

    cout << "Customer information updated." << endl;
}

// MODULE 4-2 ENHANCEMENT:
// I added this function to allow users to search for customers
// by entering their name.
//
// This uses a linear search to check customer records in the vector.
void SearchCustomer() {
    string searchName;

    cout << "Enter the customer name to search: ";

    // Clear leftover input before reading the customer name.
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    getline(cin, searchName);

    bool found = false;

    // MODULE 4-2 ENHANCEMENT:
    // Linear search checks each customer in the vector
    // until a matching name is found.
    for (const Customer& customer : customers) {

        if (customer.name == searchName) {
            cout << "\nCustomer found!" << endl;
            cout << customer.name << ": "
                << customer.serviceNumber << endl;

            found = true;
            break;
        }
    }

    // Display a message if no matching customer is found.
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

    int choice;

    do {
        cout << "\nClient Management Menu" << endl;
        cout << "1. Display customer information" << endl;
        cout << "2. Change customer information" << endl;
        cout << "3. Exit" << endl;

        // MODULE 4-2 ENHANCEMENT:
        // Added a fourth menu option for searching customer records.
        cout << "4. Search for a customer" << endl;

        choice = ReadInteger("Enter your choice: ", 1, 4);

        if (choice == 1) {
            DisplayInfo();
        }
        else if (choice == 2) {
            ChangeCustomerChoice();
        }
        else if (choice == 4) {

            // MODULE 4-2 ENHANCEMENT:
            // Call the search function when option 4 is selected.
            SearchCustomer();
        }

    } while (choice != 3);

    cout << "Goodbye!" << endl;

    return 0;
}
