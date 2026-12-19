
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <ctime>
#include <limits>
#include <sstream>
using namespace std;

// Customer Class
class Customer {
public:
    int customerID;
    string name;
    string phone;

    Customer(int id, string n, string p) {
        customerID = id;
        name = n;
        phone = p;
    }

    void displayCustomer() {
        cout << "\nCustomer ID: " << customerID;
        cout << "\nName: " << name;
        cout << "\nPhone: " << phone << endl;
    }
};

// Account Class
class Account {
public:
    long long accountNumber;
    int customerID;
    double balance;

    Account(long long accNo, int custID) {
        accountNumber = accNo;
        customerID = custID;
        balance = 0.0;
    }

    void deposit(double amount) {
        balance += amount;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) {
            return false;
        }

        balance -= amount;
        return true;
    }

    void displayAccount() {
        cout << "\nAccount Number: " << accountNumber;
        cout << "\nCustomer ID: " << customerID;
        cout << "\nCurrent Balance: Rs. "
             << fixed << setprecision(2) << balance << endl;
    }
};

// Transaction Class
class Transaction {
public:
    string type;
    long long account1;
    long long account2;
    double amount;
    time_t transactionTime;

    Transaction(string t, long long a1,
                long long a2, double amt) {
        type = t;
        account1 = a1;
        account2 = a2;
        amount = amt;
        transactionTime = time(nullptr);
    }

    void displayTransaction() {
        cout << "\nTransaction Type: " << type;
        cout << "\nAccount: " << account1;

        if (account2 != 0) {
            cout << "\nRelated Account: " << account2;
        }

        cout << "\nAmount: Rs. "
             << fixed << setprecision(2) << amount;

        cout << "\nDate and Time: "
             << put_time(localtime(&transactionTime),
                         "%d-%m-%Y %H:%M:%S");

        cout << "\n-----------------------------\n";
    }

    void saveToFile() {
        ofstream file("transactions.txt", ios::app);

        if (file) {
            file << type << "|"
                 << account1 << "|"
                 << account2 << "|"
                 << amount << "|"
                 << transactionTime << "\n";
        }
    }
};

// Banking System Class
class BankingSystem {
private:
    vector<Customer> customers;
    vector<Account> accounts;
    vector<Transaction> transactions;

    int nextCustomerID = 1;
    long long nextAccountNumber = 100001;

    // Find customer
    Customer* findCustomer(int id) {
        for (auto &c : customers) {
            if (c.customerID == id)
                return &c;
        }
        return nullptr;
    }

    // Find account
    Account* findAccount(long long number) {
        for (auto &a : accounts) {
            if (a.accountNumber == number)
                return &a;
        }
        return nullptr;
    }

    // Record and save transaction
    void recordTransaction(string type,
                           long long a1,
                           long long a2,
                           double amount) {
        Transaction t(type, a1, a2, amount);

        transactions.push_back(t);
        t.saveToFile();
    }

public:

    // Create Customer
    void createCustomer() {
        string name, phone;

        cout << "\n===== CREATE CUSTOMER =====\n";

        cout << "Enter customer name: ";
        getline(cin >> ws, name);

        cout << "Enter phone number: ";
        cin >> phone;

        if (name.empty() || phone.empty()) {
            cout << "Invalid customer details!\n";
            return;
        }

        Customer c(nextCustomerID++, name, phone);
        customers.push_back(c);

        cout << "\nCustomer created successfully!\n";
        cout << "Customer ID: " << c.customerID << endl;
    }

    // Create Account
    void createAccount() {
        int id;

        cout << "\nEnter Customer ID: ";
        cin >> id;

        Customer* customer = findCustomer(id);

        if (customer == nullptr) {
            cout << "Customer not found!\n";
            return;
        }

        Account a(nextAccountNumber++, id);
        accounts.push_back(a);

        cout << "\nAccount created successfully!\n";
        cout << "Account Number: " << a.accountNumber << endl;
    }

    // Deposit Money
    void depositMoney() {
        long long number;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> number;

        Account* account = findAccount(number);

        if (account == nullptr) {
            cout << "Account not found!\n";
            return;
        }

        cout << "Enter deposit amount: Rs. ";
        cin >> amount;

        if (amount <= 0) {
            cout << "Invalid deposit amount!\n";
            return;
        }

        account->deposit(amount);

        recordTransaction("Deposit", number, 0, amount);

        cout << "\nDeposit successful!\n";
        cout << "Updated Balance: Rs. "
             << fixed << setprecision(2)
             << account->balance << endl;
    }

    // Withdraw Money
    void withdrawMoney() {
        long long number;
        double amount;

        cout << "\nEnter Account Number: ";
        cin >> number;

        Account* account = findAccount(number);

        if (account == nullptr) {
            cout << "Account not found!\n";
            return;
        }

        cout << "Enter withdrawal amount: Rs. ";
        cin >> amount;

        if (!account->withdraw(amount)) {
            cout << "Invalid amount or insufficient balance!\n";
            return;
        }

        recordTransaction("Withdrawal", number, 0, amount);

        cout << "\nWithdrawal successful!\n";
        cout << "Remaining Balance: Rs. "
             << fixed << setprecision(2)
             << account->balance << endl;
    }

    // Transfer Money
    void transferMoney() {
        long long from, to;
        double amount;

        cout << "\nEnter sender account number: ";
        cin >> from;

        Account* sender = findAccount(from);

        if (sender == nullptr) {
            cout << "Sender account not found!\n";
            return;
        }

        cout << "Enter receiver account number: ";
        cin >> to;

        Account* receiver = findAccount(to);

        if (receiver == nullptr) {
            cout << "Receiver account not found!\n";
            return;
        }

        if (from == to) {
            cout << "Cannot transfer to the same account!\n";
            return;
        }

        cout << "Enter transfer amount: Rs. ";
        cin >> amount;

        if (amount <= 0 || amount > sender->balance) {
            cout << "Invalid amount or insufficient balance!\n";
            return;
        }

        sender->balance -= amount;
        receiver->balance += amount;

        recordTransaction("Transfer", from, to, amount);

        cout << "\nTransfer successful!\n";
        cout << "Sender Balance: Rs. "
             << sender->balance << endl;
        cout << "Receiver Balance: Rs. "
             << receiver->balance << endl;
    }

    // Display Account Information
    void displayAccountInfo() {
        long long number;

        cout << "\nEnter Account Number: ";
        cin >> number;

        Account* account = findAccount(number);

        if (account == nullptr) {
            cout << "Account not found!\n";
            return;
        }

        cout << "\n===== ACCOUNT INFORMATION =====\n";

        account->displayAccount();

        Customer* customer = findCustomer(account->customerID);

        if (customer != nullptr) {
            customer->displayCustomer();
        }

        cout << "\n===== TRANSACTION HISTORY =====\n";

        bool found = false;

        for (auto &t : transactions) {
            if (t.account1 == number || t.account2 == number) {
                t.displayTransaction();
                found = true;
            }
        }

        if (!found) {
            cout << "No transactions available.\n";
        }
    }

    // Display Recent Transactions
    void recentTransactions() {
        int count;

        cout << "\nHow many recent transactions do you want to view? ";
        cin >> count;

        if (count <= 0) {
            cout << "Invalid number!\n";
            return;
        }

        if (transactions.empty()) {
            cout << "No transactions available.\n";
            return;
        }

        cout << "\n===== RECENT TRANSACTIONS =====\n";

        int start = (int)transactions.size() - count;

        if (start < 0)
            start = 0;

        for (int i = (int)transactions.size() - 1;
             i >= start; i--) {
            transactions[i].displayTransaction();
        }
    }

    // Display All Customers
    void displayCustomers() {
        cout << "\n===== CUSTOMER LIST =====\n";

        if (customers.empty()) {
            cout << "No customers available.\n";
            return;
        }

        for (auto &c : customers) {
            c.displayCustomer();
            cout << "-----------------------------\n";
        }
    }

    // Main Menu
    void menu() {
        int choice;

        do {
            cout << "\n================================\n";
            cout << "       BANKING SYSTEM\n";
            cout << "================================\n";

            cout << "1. Create Customer\n";
            cout << "2. Create Account\n";
            cout << "3. Deposit Money\n";
            cout << "4. Withdraw Money\n";
            cout << "5. Transfer Funds\n";
            cout << "6. View Account Information\n";
            cout << "7. View Recent Transactions\n";
            cout << "8. View All Customers\n";
            cout << "9. Exit\n";

            cout << "================================\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                cout << "Invalid input! Please enter a number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            switch (choice) {
                case 1:
                    createCustomer();
                    break;

                case 2:
                    createAccount();
                    break;

                case 3:
                    depositMoney();
                    break;

                case 4:
                    withdrawMoney();
                    break;

                case 5:
                    transferMoney();
                    break;

                case 6:
                    displayAccountInfo();
                    break;

                case 7:
                    recentTransactions();
                    break;

                case 8:
                    displayCustomers();
                    break;

                case 9:
                    cout << "\nThank you for using our Banking System!\n";
                    break;

                default:
                    cout << "Invalid choice! Try again.\n";
            }

        } while (choice != 9);
    }
};

// Main Function
int main() {
    BankingSystem bank;

    bank.menu();

    return 0;
}
