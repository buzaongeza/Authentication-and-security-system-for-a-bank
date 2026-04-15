#ifndef AUTHENTICATION_AND_SECURITY_SYSTEM_H
#define AUTHENTICATION_AND_SECURITY_SYSTEM_H

#include <iostream>
#include <string>
using namespace std;

//  ----TELLER ----
class Teller {
public:
    char tellerID[10];
    char fullName[50];
    char password[20];
    char branchCode[10];
    void display();
};

// ---- CUSTOMER ----
class Customer {
public:
    char accountNumber[30];
    char fullName[50];
    char pin[10];
    double balance;
};

// ---- TRANSACTION LOG ----
struct Transaction {
    char accountNumber[30];
    char type[20];       // "Deposit", "Withdraw", "Transfer Out", "Transfer In"
    double amount;
    double balanceAfter;
};

// ---- FUNCTIONS----
string encryptPassword(string password);

// Teller
void initializeTellers();
bool loginTeller(string id, string pass, Teller &loggedTeller);

// Customer
string generatePIN();
string generateAccountNumber(string branchCode);
void saveCustomer(Customer c);
void updateCustomer(Customer c);
bool loginCustomer(string acc, string pin, Customer &loggedCustomer);

// Teller features
void viewCustomers();
bool findCustomer(string acc, Customer &c);

// Transactions
void logTransaction(string acc, string type, double amount, double balanceAfter);
void deposit(Customer &c);
void withdraw(Customer &c);
void transfer(Customer &sender);

// Customer features
void viewStatement(Customer c);
void changePIN(Customer &c);

#endif
