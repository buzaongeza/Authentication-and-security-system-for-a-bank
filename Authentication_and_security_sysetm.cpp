#include "Authentication_and_security_system.h"
#include <fstream>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iomanip>

// ----ENCRYPTION FOR PASSWORD----
string encryptPassword(string password) {
    for (int i = 0; i < (int)password.length(); i++) {
        password[i] += 2;
    }
    return password;
}

// ----TELLER-----
void initializeTellers() {
    // Only create tellers.dat if it does not already exist
    ifstream check("tellers.dat", ios::binary);
    if (check.good()) {
        check.close();
        return;
    }
    check.close();

    ofstream file("tellers.dat", ios::binary);
    Teller t1;
    strcpy(t1.tellerID,  "T001");
    strcpy(t1.fullName,  "Benjamin Log");
    strcpy(t1.password,  encryptPassword("1234").c_str());
    strcpy(t1.branchCode,"B01");

    Teller t2;
    strcpy(t2.tellerID,  "T002");
    strcpy(t2.fullName,  "Robertson  Milk");
    strcpy(t2.password,  encryptPassword("2468").c_str());
    strcpy(t2.branchCode,"B02");

    Teller t3;
    strcpy(t3.tellerID,  "T003");
    strcpy(t3.fullName,  "Horace Pete");
    strcpy(t3.password,  encryptPassword("7890").c_str());
    strcpy(t3.branchCode,"B03");

    file.write((char*)&t1, sizeof(t1));
    file.write((char*)&t2, sizeof(t2));
    file.write((char*)&t3, sizeof(t3));
    file.close();
}

void Teller::display() {
    cout << "\nTeller Logged In:";
    cout << "\n  ID    : " << tellerID;
    cout << "\n  Name  : " << fullName;
    cout << "\n  Branch: " << branchCode << "\n";
}

bool loginTeller(string id, string pass, Teller &loggedTeller) {
    Teller t;
    ifstream file("tellers.dat", ios::binary);
    if (!file) {
        cout << "\nError: tellers.dat not found.\n";
        return false;
    }
    while (file.read((char*)&t, sizeof(t))) {
        if (id == t.tellerID && encryptPassword(pass) == t.password) {
            loggedTeller = t;
            cout << "\nLogin Successful!\n";
            file.close();
            return true;
        }
    }
    file.close();
    cout << "\nInvalid Teller ID or Password.\n";
    return false;
}

// -----CUSTOMER HELPERS----
string generatePIN() {
    // rand() is already in main.cpp; produces a 5-digit PIN
    int pin = 10000 + rand() % 90000;
    return to_string(pin);
}

string generateAccountNumber(string branchCode) {
    int num = rand() % 100000;
    return "ACC-" + branchCode + "-" + to_string(num);
}

void saveCustomer(Customer c) {
    ofstream file("customers.dat", ios::binary | ios::app);
    file.write((char*)&c, sizeof(c));
    file.close();
}

// Shows customers file to reflect the updated customer data
void updateCustomer(Customer updated) {
    // Loads all customers
    const int MAX = 500;
    Customer all[MAX];
    int count = 0;

    ifstream in("customers.dat", ios::binary);
    while (in.read((char*)&all[count], sizeof(Customer))) {
        count++;
        if (count >= MAX) break;
    }
    in.close();

    // finds the customer we updated and replaces them in the list
    for (int i = 0; i < count; i++) {
        if (string(all[i].accountNumber) == string(updated.accountNumber)) {
            all[i] = updated;
            break;
        }
    }

    // saves all customers back into the file, replacing the old data
    ofstream out("customers.dat", ios::binary | ios::trunc);
    for (int i = 0; i < count; i++) {
        out.write((char*)&all[i], sizeof(Customer));
    }
    out.close();
}

bool loginCustomer(string acc, string pin, Customer &loggedCustomer) {
    int attempts = 0;

    while (attempts < 3) {
        Customer c;
        ifstream file("customers.dat", ios::binary);

        if (!file) {
            cout << "\nNo customer records found.\n";
            return false;
        }

        bool found = false;
        while (file.read((char*)&c, sizeof(c))) {
            if (acc == c.accountNumber && encryptPassword(pin) == c.pin) {
                loggedCustomer = c;
                cout << "\nCustomer Login Successful!\n";
                file.close();
                return true;
            }
            if (acc == c.accountNumber) {
                found = true; // account exists but wrong PIN
            }
        }
        file.close();

        attempts++;
        if (attempts < 3) {
            if (!found) {
                cout << "\nAccount number not found.\n";
                return false;
            }
            cout << "\nWrong PIN. Attempts remaining: " << (3 - attempts)
                 << ". Try again: ";
            cin >> pin;
        }
    }

    cout << "\nAccount locked after 3 failed attempts.\n";
    return false;
}

// ---- TELLER FEATURES----
void viewCustomers() {
    Customer c;
    ifstream file("customers.dat", ios::binary);
    if (!file) {
        cout << "\nNo customer records found.\n";
        return;
    }

    cout << "\n" << left
         << setw(25) << "Account Number"
         << setw(25) << "Full Name"
         << setw(12) << "Balance" << "\n";
    cout << string(62, '-') << "\n";

    bool any = false;
    while (file.read((char*)&c, sizeof(c))) {
        cout << setw(25) << c.accountNumber
             << setw(25) << c.fullName
             << fixed << setprecision(2) << c.balance << "\n";
        any = true;
    }
    file.close();

    if (!any) cout << "No customers registered yet.\n";
}

bool findCustomer(string acc, Customer &c) {
    ifstream file("customers.dat", ios::binary);
    if (!file) return false;
    while (file.read((char*)&c, sizeof(c))) {
        if (acc == c.accountNumber) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

// ----- TRANSACTION LOG -----
void logTransaction(string acc, string type, double amount, double balanceAfter) {
    Transaction t;
    strcpy(t.accountNumber, acc.c_str());
    strcpy(t.type, type.c_str());
    t.amount       = amount;
    t.balanceAfter = balanceAfter;

    ofstream file("transactions.dat", ios::binary | ios::app);
    file.write((char*)&t, sizeof(t));
    file.close();
}

//------ TRANSACTIONS -------
void deposit(Customer &c) {
    double amount;
    cout << "\nEnter deposit amount: R";
    cin  >> amount;

    if (amount <= 0) {
        cout << "\nInvalid amount.\n";
        return;
    }

    c.balance += amount;
    updateCustomer(c);
    logTransaction(c.accountNumber, "Deposit", amount, c.balance);

    cout << fixed << setprecision(2);
    cout << "\nDeposit of R" << amount << " successful.";
    cout << "\nNew Balance: R" << c.balance << "\n";
}

void withdraw(Customer &c) {
    double amount;
    cout << "\nEnter withdrawal amount: R";
    cin  >> amount;

    if (amount <= 0) {
        cout << "\nInvalid amount.\n";
        return;
    }
    if (amount > c.balance) {
        cout << "\nInsufficient funds. Balance: R"
             << fixed << setprecision(2) << c.balance << "\n";
        return;
    }

    c.balance -= amount;
    updateCustomer(c);
    logTransaction(c.accountNumber, "Withdraw", amount, c.balance);

    cout << fixed << setprecision(2);
    cout << "\nWithdrawal of R" << amount << " successful.";
    cout << "\nNew Balance: R" << c.balance << "\n";
}

void transfer(Customer &sender) {
    string destAcc;
    cout << "\nEnter destination account number: ";
    cin  >> destAcc;

    if (destAcc == sender.accountNumber) {
        cout << "\nCannot transfer to your own account.\n";
        return;
    }

    Customer receiver;
    if (!findCustomer(destAcc, receiver)) {
        cout << "\nDestination account not found.\n";
        return;
    }

    double amount;
    cout << "Enter transfer amount: R";
    cin  >> amount;

    if (amount <= 0) {
        cout << "\nInvalid amount.\n";
        return;
    }
    if (amount > sender.balance) {
        cout << "\nInsufficient funds. Balance: R"
             << fixed << setprecision(2) << sender.balance << "\n";
        return;
    }

    sender.balance   -= amount;
    receiver.balance += amount;

    updateCustomer(sender);
    updateCustomer(receiver);

    logTransaction(sender.accountNumber,   "Transfer Out", amount, sender.balance);
    logTransaction(receiver.accountNumber, "Transfer In",  amount, receiver.balance);

    cout << fixed << setprecision(2);
    cout << "\nTransfer of R" << amount << " to " << destAcc << " successful.";
    cout << "\nYour new balance: R" << sender.balance << "\n";
}

//  ------CUSTOMER FEATURES-----
void viewStatement(Customer c) {
    cout << fixed << setprecision(2);
    cout << "\n--- ACCOUNT STATEMENT ---";
    cout << "\nAccount : " << c.accountNumber;
    cout << "\nName    : " << c.fullName;
    cout << "\nBalance : R" << c.balance;

    cout << "\n\n--- TRANSACTION HISTORY ---\n";
    cout << left
         << setw(25) << "Account"
         << setw(18) << "Type"
         << setw(12) << "Amount"
         << setw(12) << "Balance After" << "\n";
    cout << string(67, '-') << "\n";

    Transaction t;
    ifstream file("transactions.dat", ios::binary);
    bool any = false;
    while (file.read((char*)&t, sizeof(t))) {
        if (string(t.accountNumber) == string(c.accountNumber)) {
            cout << setw(25) << t.accountNumber
                 << setw(18) << t.type
                 << "R" << setw(11) << t.amount
                 << "R" << t.balanceAfter << "\n";
            any = true;
        }
    }
    file.close();
    if (!any) cout << "No transactions recorded yet.\n";
}

void changePIN(Customer &c) {
    string oldPIN, newPIN, confirmPIN;
    cout << "\nEnter current PIN: ";
    cin  >> oldPIN;

    if (encryptPassword(oldPIN) != string(c.pin)) {
        cout << "\nIncorrect current PIN.\n";
        return;
    }

    cout << "Enter new PIN (5 digits): ";
    cin  >> newPIN;

    if (newPIN.length() != 5) {
        cout << "\nPIN must be exactly 5 digits.\n";
        return;
    }
    // Ensure all characters are digits
    for (char ch : newPIN) {
        if (ch < '0' || ch > '9') {
            cout << "\nPIN must contain digits only.\n";
            return;
        }
    }

    cout << "Confirm new PIN: ";
    cin  >> confirmPIN;

    if (newPIN != confirmPIN) {
        cout << "\nPINs do not match.\n";
        return;
    }

    strcpy(c.pin, encryptPassword(newPIN).c_str());
    updateCustomer(c);
    cout << "\nPIN changed successfully.\n";
}
