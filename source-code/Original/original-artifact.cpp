#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Customer data
string name1 = "Customer 1";
string name2 = "Customer 2";
string name3 = "Customer 3";
string name4 = "Customer 4";
string name5 = "Customer 5";

int num1 = 100;
int num2 = 200;
int num3 = 300;
int num4 = 400;
int num5 = 500;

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

void DisplayInfo() {
    // IDENTIFIED VULNERABILITY:
    // All customer records are displayed without record-level
    // authorization. Production code must check user permissions.
    cout << "\nCustomer Information" << endl;
    cout << name1 << ": " << num1 << endl;
    cout << name2 << ": " << num2 << endl;
    cout << name3 << ": " << num3 << endl;
    cout << name4 << ": " << num4 << endl;
    cout << name5 << ": " << num5 << endl;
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

    if (changechoice == 1) {
        num1 = newservice;
    } else if (changechoice == 2) {
        num2 = newservice;
    } else if (changechoice == 3) {
        num3 = newservice;
    } else if (changechoice == 4) {
        num4 = newservice;
    } else if (changechoice == 5) {
        num5 = newservice;
    }

    cout << "Customer information updated." << endl;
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

        // FIX: Validate menu input and recover from invalid input.
        choice = ReadInteger("Enter your choice: ", 1, 3);

        if (choice == 1) {
            DisplayInfo();
        } else if (choice == 2) {
            ChangeCustomerChoice();
        }

    } while (choice != 3);

    cout << "Goodbye!" << endl;
    return 0;
}