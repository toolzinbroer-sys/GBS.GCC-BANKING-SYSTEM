#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

const int TOTAL_USERS = 25;

// DISPLAY MAIN MENU
void displayMainMenu() {
    cout << "|==============================|" << endl;
    cout << "|       GCC BANK TERMINAL      |" << endl;
    cout << "|==============================|" << endl;
    cout << "1. Create New Account" << endl;
    cout << "2. Login" << endl;
    cout << "3. Exit" << endl;
    cout << "Enter choice: ";
}

// DISPLAY BANKING MENU
void displayBankMenu() {
    cout << "|==============================|" << endl;
    cout << "|          GCC BANK            |" << endl;
    cout << "|==============================|" << endl;
    cout << "1. Deposit" << endl;
    cout << "2. Withdraw" << endl;
    cout << "3. Send Cash" << endl;
    cout << "4. Check Balance" << endl;
    cout << "5. Logout" << endl;
    cout << "Enter choice: ";
}

// SAVE ACCOUNTS TO FILE
void saveAccounts(int accounts[], string names[],
                  string pins[], double balances[]) {

    ofstream file("gcc_bank_accounts.txt");

    for (int i = 0; i < TOTAL_USERS; i++) {
        if (accounts[i] != 0) {
            file << accounts[i] << "|"
                 << names[i] << "|"
                 << pins[i] << "|"
                 << balances[i] << endl;
        }
    }

    file.close();
}

// LOAD PREVIOUSLY SAVED ACCOUNTS
int loadAccounts(int accounts[], string names[],
                 string pins[], double balances[]) {

    ifstream file("gcc_bank_accounts.txt");

    string line;
    int count = 0;
    int highestAccount = 1000;

    while (getline(file, line) && count < TOTAL_USERS) {

        stringstream ss(line);

        string accountText;
        string balanceText;

        getline(ss, accountText, '|');
        getline(ss, names[count], '|');
        getline(ss, pins[count], '|');
        getline(ss, balanceText, '|');

        if (accountText.empty() || balanceText.empty()) {
            continue;
        }

        accounts[count] = stoi(accountText);
        balances[count] = stod(balanceText);

        if (accounts[count] > highestAccount) {
            highestAccount = accounts[count];
        }

        count++;
    }

    file.close();

    return highestAccount + 1;
}

// FIND ACCOUNT
int findUserIndex(int accounts[], int targetAccount) {

    for (int i = 0; i < TOTAL_USERS; i++) {

        if (accounts[i] == targetAccount) {
            return i;
        }
    }

    return -1;
}

// CHECK WHETHER PIN HAS FOUR DIGITS
bool validPin(string pin) {

    if (pin.length() != 4) {
        return false;
    }

    for (int i = 0; i < 4; i++) {

        if (!isdigit(static_cast<unsigned char>(pin[i]))) {
            return false;
        }
    }

    return true;
}

// CREATE NEW ACCOUNT
void registerAccount(int accounts[], string names[],
                     string pins[], double balances[],
                     int &nextAccountNumber) {

    int index = -1;

    for (int i = 0; i < TOTAL_USERS; i++) {

        if (accounts[i] == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        cout << "Sorry! GCC Bank has reached its 25 account limit." << endl;
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "========== CREATE ACCOUNT ==========" << endl;

    cout << "Enter your full name: ";
    getline(cin, names[index]);

    if (names[index].empty()) {
        cout << "Error: Name cannot be empty." << endl;
        return;
    }

    string pin;

    do {
        cout << "Create your 4-digit PIN: ";
        cin >> pin;

        if (!validPin(pin)) {
            cout << "Invalid PIN! Enter exactly 4 digits." << endl;
        }

    } while (!validPin(pin));

    cout << "Confirm your PIN: ";

    string confirmPin;
    cin >> confirmPin;

    while (confirmPin != pin) {

        cout << "PINs do not match. Try again: ";
        cin >> confirmPin;
    }

    accounts[index] = nextAccountNumber;
    pins[index] = pin;
    balances[index] = 0.00;

    cout << "Account successfully created!" << endl;
    cout << "Welcome to GCC Bank, " << names[index] << "!" << endl;
    cout << "Your account number is: " << accounts[index] << endl;
    cout << "Your starting balance is: R0.00" << endl;

    nextAccountNumber++;

    saveAccounts(accounts, names, pins, balances);
}

// LOGIN
int login(int accounts[], string names[], string pins[]) {

    int accountNumber;
    string inputPin;

    cout << "========== GCC BANK LOGIN ==========" << endl;

    cout << "Enter account number: ";
    cin >> accountNumber;

    cout << "Enter your PIN: ";
    cin >> inputPin;

    int index = findUserIndex(accounts, accountNumber);

    if (index != -1 && pins[index] == inputPin) {

        cout << "Access Granted!" << endl;
        cout << "Welcome back, " << names[index] << "!" << endl;

        return index;
    }

    cout << "Error: Incorrect account number or PIN." << endl;

    return -1;
}

// DEPOSIT MONEY
void deposit(double balances[], int userIndex) {

    double amount;

    cout << "\nEnter amount to deposit: R";
    cin >> amount;

    if (amount <= 0) {

        cout << "Error: Amount must be greater than zero." << endl;

    } else {

        balances[userIndex] += amount;

        cout << "Success! R" << amount
             << " deposited successfully." << endl;
    }
}

// WITHDRAW MONEY
void withdraw(double balances[], int userIndex) {

    double amount;

    cout << "\nEnter amount to withdraw: R";
    cin >> amount;

    if (amount <= 0) {

        cout << "Error: Amount must be greater than zero." << endl;

    } else if (amount > balances[userIndex]) {

        cout << "Error: Insufficient funds!" << endl;

    } else {

        balances[userIndex] -= amount;

        cout << "Success! Please collect your R"
             << amount << endl;
    }
}

// SEND CASH
void sendCash(string names[], int accounts[],
              double balances[], int senderIndex) {

    int recipientAccount;
    double amount;

    cout << "Enter recipient account number: ";
    cin >> recipientAccount;

    int recipientIndex = findUserIndex(accounts, recipientAccount);

    if (recipientIndex == -1) {

        cout << "Error: Account not found." << endl;
        return;
    }

    if (recipientIndex == senderIndex) {

        cout << "Error: You cannot send money to yourself." << endl;
        return;
    }

    cout << "Sending money to "
         << names[recipientIndex] << endl;

    cout << "Enter amount to transfer: R";
    cin >> amount;

    if (amount <= 0) {

        cout << "Error: Amount must be greater than zero." << endl;

    } else if (amount > balances[senderIndex]) {

        cout << "Error: Insufficient funds." << endl;

    } else {

        balances[senderIndex] -= amount;
        balances[recipientIndex] += amount;

        cout << "Transfer successful!" << endl;
        cout << "R" << amount << " sent to "
             << names[recipientIndex] << endl;
    }
}

// CHECK BALANCE
void checkBalance(string names[], double balances[], int userIndex) {

    cout << "========== ACCOUNT DETAILS ==========" << endl;

    cout << "Customer: " << names[userIndex] << endl;

    cout << "Balance: R"
         << balances[userIndex] << endl;
}

// CUSTOMER BANKING MENU
void bankingMenu(int accounts[], string names[],
                 string pins[], double balances[],
                 int userIndex) {

    int choice;

    do {

        displayBankMenu();
        cin >> choice;

        switch (choice) {

            case 1:
                deposit(balances, userIndex);
                break;

            case 2:
                withdraw(balances, userIndex);
                break;

            case 3:
                sendCash(names, accounts, balances, userIndex);
                break;

            case 4:
                checkBalance(names, balances, userIndex);
                break;

            case 5:
                cout << "You have successfully logged out." << endl;
                cout << "Thank you for choosing GCC Bank!" << endl;
                break;

            default:
                cout << "Invalid selection. Choose 1-5." << endl;
        }

        // SAVE CHANGES AFTER EVERY TRANSACTION
        saveAccounts(accounts, names, pins, balances);

    } while (choice != 5);
}

// MAIN PROGRAM
int main() {

    int accounts[TOTAL_USERS] = {0};

    string names[TOTAL_USERS];
    string pins[TOTAL_USERS];

    double balances[TOTAL_USERS] = {0};

    int nextAccountNumber = loadAccounts(
        accounts, names, pins, balances
    );

    int choice;

    cout << fixed << setprecision(2);

    cout << "|================================|" << endl;
    cout << "|     WELCOME TO GCC BANK        |" << endl;
    cout << "|================================|" << endl;

    do {

        displayMainMenu();
        cin >> choice;

        switch (choice) {

            case 1:
                registerAccount(
                    accounts, names, pins,
                    balances, nextAccountNumber
                );
                break;

            case 2: {

                int currentUserIndex = login(
                    accounts, names, pins
                );

                if (currentUserIndex != -1) {

                    bankingMenu(
                        accounts, names, pins,
                        balances, currentUserIndex
                    );
                }

                break;
            }

            case 3:
                cout << "Thank you for using GCC Bank. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid selection. Choose 1-3." << endl;
        }

    } while (choice != 3);

    saveAccounts(accounts, names, pins, balances);

    return 0;
}
