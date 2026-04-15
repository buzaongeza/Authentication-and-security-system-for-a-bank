#include <iostream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include "Authentication_and_security_system.h"

using namespace std;

int main() {

    // seed random so we get different PINs and account numbers each time the program runs
    srand((unsigned int)time(nullptr));

    // Create tellers.dat only if it does not already exist
    initializeTellers();

    int choice;

    do {
        cout << "\n===== BANK SYSTEM =====";
        cout << "\n1. Teller Login";
        cout << "\n2. Customer Login";
        cout << "\n3. Exit";
        cout << "\nChoice: ";
        cin  >> choice;

        //---TELLER LOGIN----
        if (choice == 1) {

            string id, pass;
            cout << "Enter Teller ID: ";
            cin  >> id;
            cout << "Enter Password: ";
            cin  >> pass;

            Teller t;

            if (loginTeller(id, pass, t)) {

                t.display();

                int option;
                do {
                    cout << "\n--- TELLER MENU ---";
                    cout << "\n1. Register Customer";
                    cout << "\n2. View Customers";
                    cout << "\n3. Process Transaction";
                    cout << "\n4. Branch Report";
                    cout << "\n5. Logout";
                    cout << "\nChoice: ";
                    cin  >> option;

                    if (option == 1) {
                        Customer c;

                        cout << "Enter Customer Name: ";
                        cin.ignore();
                        cin.getline(c.fullName, 50);

                        string acc = generateAccountNumber(t.branchCode);
                        strcpy(c.accountNumber, acc.c_str());

                        string pin = generatePIN();
                        strcpy(c.pin, encryptPassword(pin).c_str());

                        c.balance = 0.0;
                        cout << "Enter Initial Balance: R";
                        cin  >> c.balance;

                        saveCustomer(c);

                        cout << "\nAccount Created Successfully!";
                        cout << "\n  Account Number : " << acc;
                        cout << "\n  PIN            : " << pin;
                        cout << "\n  (Give these to the customer securely)\n";
                    }

                    else if (option == 2) {
                        viewCustomers();
                    }

                    else if (option == 3) {
                        string acc;
                        cout << "Enter account number: ";
                        cin  >> acc;

                        Customer c;
                        if (findCustomer(acc, c)) {
                            int tchoice;
                            cout << "\n1. Deposit  2. Withdraw\nChoice: ";
                            cin  >> tchoice;

                            if      (tchoice == 1) deposit(c);
                            else if (tchoice == 2) withdraw(c);
                            else cout << "\nInvalid option.\n";
                        } else {
                            cout << "\nAccount not found.\n";
                        }
                    }

                    else if (option == 4) {
                        cout << "\n--- BRANCH REPORT (Branch: "
                             << t.branchCode << ") ---\n";
                        viewCustomers();
                    }

                    else if (option != 5) {
                        cout << "\nInvalid option.\n";
                    }

                } while (option != 5);

                cout << "\nLogged out.\n";
            }
        }

        // ---CUSTOMER LOGIN---
        else if (choice == 2) {

            string acc, pin;
            cout << "Enter Account Number: ";
            cin  >> acc;
            cout << "Enter PIN: ";
            cin  >> pin;

            Customer c;

            if (loginCustomer(acc, pin, c)) {

                int option;
                do {
                    cout << "\n--- CUSTOMER MENU ---";
                    cout << "\n1. View Balance";
                    cout << "\n2. Deposit";
                    cout << "\n3. Withdraw";
                    cout << "\n4. Transfer";
                    cout << "\n5. Statement";
                    cout << "\n6. Change PIN";
                    cout << "\n7. Logout";
                    cout << "\nChoice: ";
                    cin  >> option;

                    if      (option == 1) {
                        // Show balance only (quick view)
                        cout << "\nCurrent Balance: R"
                             << fixed << c.balance << "\n";
                    }
                    else if (option == 2) deposit(c);
                    else if (option == 3) withdraw(c);
                    else if (option == 4) transfer(c);
                    else if (option == 5) viewStatement(c);
                    else if (option == 6) changePIN(c);
                    else if (option != 7) cout << "\nInvalid option.\n";

                } while (option != 7);

                cout << "\nLogged out.\n";
            }
        }

        else if (choice != 3) {
            cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 3);

    cout << "\nGoodbye!\n";
    return 0;
}
