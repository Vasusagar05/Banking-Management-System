
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <ctime>
#include <cmath>
#include <limits>

using namespace std;

// =====================================
// BASE CLASS: ACCOUNT
// =====================================

class Account {
protected:
    int accountNumber;
    string holderName;
    double balance;

public:
    Account(int number, string name, double amount) {
        accountNumber = number;
        holderName = name;
        balance = amount;
    }

    virtual string getAccountType() {
        return "General";
    }

    int getAccountNumber() {
        return accountNumber;
    }

    string getHolderName() {
        return holderName;
    }

    double getBalance() {
        return balance;
    }

    void deposit(double amount) {
        balance = balance + amount;
    }

    bool withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance = balance - amount;
            return true;
        }

        return false;
    }

    virtual void display() {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nHolder Name    : " << holderName;
        cout << "\nAccount Type   : " << getAccountType();
        cout << "\nBalance        : Rs. "
             << fixed << setprecision(2) << balance << endl;
    }
};

// =====================================
// DERIVED CLASS: SAVINGS ACCOUNT
// =====================================

class SavingsAccount : public Account {
public:
    SavingsAccount(int number, string name, double amount)
        : Account(number, name, amount) {
    }

    string getAccountType() override {
        return "Savings";
    }
};

// =====================================
// TRANSACTION CLASS
// =====================================

class Transaction {
public:
    string date;
    string type;
    int fromAccount;
    int toAccount;
    double amount;

    Transaction(string t, int from, int to, double amt) {
        type = t;
        fromAccount = from;
        toAccount = to;
        amount = amt;

        time_t now = time(0);
        date = ctime(&now);

        if (!date.empty() && date.back() == '\n') {
            date.pop_back();
        }
    }

    void display() {
        cout << "\nDate          : " << date;
        cout << "\nTransaction   : " << type;
        cout << "\nFrom Account  : " << fromAccount;
        cout << "\nTo Account    : " << toAccount;
        cout << "\nAmount        : Rs. "
             << fixed << setprecision(2) << amount;
        cout << "\n-----------------------------\n";
    }
};

// =====================================
// BANK CLASS
// =====================================

class Bank {
private:
    vector<SavingsAccount> accounts;
    vector<Transaction> transactions;

    int nextAccountNumber;

    // Find account position
    int findAccount(int number) {
        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].getAccountNumber() == number) {
                return i;
            }
        }

        return -1;
    }

    // Save accounts
    void saveAccounts() {
        ofstream file("accounts.txt");

        for (int i = 0; i < accounts.size(); i++) {
            file << accounts[i].getAccountNumber() << "|"
                 << accounts[i].getHolderName() << "|"
                 << accounts[i].getBalance() << "\n";
        }

        file.close();
    }

    // Save transactions
    void saveTransactions() {
        ofstream file("transactions.txt");

        for (int i = 0; i < transactions.size(); i++) {
            file << transactions[i].date << "|"
                 << transactions[i].type << "|"
                 << transactions[i].fromAccount << "|"
                 << transactions[i].toAccount << "|"
                 << transactions[i].amount << "\n";
        }

        file.close();
    }

    // Load accounts
    void loadAccounts() {
        ifstream file("accounts.txt");

        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string number, name, balance;

            if (!getline(ss, number, '|') ||
                !getline(ss, name, '|') ||
                !getline(ss, balance)) {
                continue;
            }

            try {
                int id = stoi(number);
                double amount = stod(balance);

                if (id <= 0 || amount < 0 ||
                    !std::isfinite(amount)) {
                    continue;
                }

                if (findAccount(id) == -1) {
                    accounts.push_back(
                        SavingsAccount(id, name, amount)
                    );

                    if (id >= nextAccountNumber) {
                        nextAccountNumber = id + 1;
                    }
                }
            }
            catch (...) {
                cout << "Invalid account record skipped.\n";
            }
        }

        file.close();
    }

    // Load transactions
    void loadTransactions() {
        ifstream file("transactions.txt");

        string line;

        while (getline(file, line)) {
            stringstream ss(line);

            string date, type, from, to, amount;

            if (!getline(ss, date, '|') ||
                !getline(ss, type, '|') ||
                !getline(ss, from, '|') ||
                !getline(ss, to, '|') ||
                !getline(ss, amount)) {
                continue;
            }

            try {
                int sender = stoi(from);
                int receiver = stoi(to);
                double value = stod(amount);

                if (!std::isfinite(value) || value <= 0) {
                    continue;
                }

                Transaction t(type, sender, receiver, value);
                t.date = date;

                transactions.push_back(t);
            }
            catch (...) {
                cout << "Invalid transaction record skipped.\n";
            }
        }

        file.close();
    }

    // Add transaction
    void addTransaction(string type, int from,
                        int to, double amount) {

        Transaction t(type, from, to, amount);

        transactions.push_back(t);

        saveTransactions();
    }

    // Read integer safely
    int readNumber(string message) {
        int number;

        while (true) {
            cout << message;

            if (cin >> number) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return number;
            }

            cout << "Invalid input. Enter a valid number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    // Read valid amount
    double readAmount(string message) {
        double amount;

        while (true) {
            cout << message;

            if (cin >> amount &&
                std::isfinite(amount) &&
                amount > 0 &&
                amount <= 1000000000000.0) {

                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return amount;
            }

            cout << "Invalid amount. Try again.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

public:

    // Constructor
    Bank() {
        nextAccountNumber = 1001;

        loadAccounts();
        loadTransactions();
    }

    // =====================================
    // CREATE ACCOUNT
    // =====================================

    void createAccount() {
        string name;

        cout << "Enter Account Holder Name: ";
        getline(cin, name);

        if (name.empty() ||
            name.find_first_not_of(" \t") == string::npos) {
            cout << "Invalid name.\n";
            return;
        }

        int number = nextAccountNumber++;

        accounts.push_back(
            SavingsAccount(number, name, 0.0)
        );

        saveAccounts();

        cout << "\nAccount Created Successfully!\n";
        cout << "Account Number: " << number << endl;
    }

    // =====================================
    // DEPOSIT MONEY
    // =====================================

    void depositMoney() {
        int number = readNumber("Enter Account Number: ");

        int index = findAccount(number);

        if (index == -1) {
            cout << "Account Not Found!\n";
            return;
        }

        double amount = readAmount("Enter Deposit Amount: ");

        accounts[index].deposit(amount);

        addTransaction("DEPOSIT", number, number, amount);

        saveAccounts();

        cout << "\nDeposit Successful!\n";
        cout << "New Balance: Rs. "
             << accounts[index].getBalance() << endl;
    }

    // =====================================
    // WITHDRAW MONEY
    // =====================================

    void withdrawMoney() {
        int number = readNumber("Enter Account Number: ");

        int index = findAccount(number);

        if (index == -1) {
            cout << "Account Not Found!\n";
            return;
        }

        double amount = readAmount("Enter Withdrawal Amount: ");

        if (accounts[index].withdraw(amount)) {

            addTransaction("WITHDRAW", number, number, amount);

            saveAccounts();

            cout << "\nWithdrawal Successful!\n";
            cout << "Remaining Balance: Rs. "
                 << accounts[index].getBalance() << endl;
        }
        else {
            cout << "\nInsufficient Balance!\n";
        }
    }

    // =====================================
    // TRANSFER MONEY
    // =====================================

    void transferMoney() {
        int sender = readNumber("Enter Sender Account Number: ");

        int receiver = readNumber("Enter Receiver Account Number: ");

        if (sender == receiver) {
            cout << "Cannot transfer to the same account!\n";
            return;
        }

        int senderIndex = findAccount(sender);
        int receiverIndex = findAccount(receiver);

        if (senderIndex == -1 || receiverIndex == -1) {
            cout << "Invalid Account Number!\n";
            return;
        }

        double amount = readAmount("Enter Transfer Amount: ");

        if (accounts[senderIndex].withdraw(amount)) {

            accounts[receiverIndex].deposit(amount);

            addTransaction("TRANSFER", sender, receiver, amount);

            saveAccounts();

            cout << "\nTransfer Successful!\n";

            cout << "Sender Balance: Rs. "
                 << accounts[senderIndex].getBalance() << endl;

            cout << "Receiver Balance: Rs. "
                 << accounts[receiverIndex].getBalance() << endl;
        }
        else {
            cout << "Insufficient Balance!\n";
        }
    }

    // =====================================
    // CHECK BALANCE
    // =====================================

    void checkBalance() {
        int number = readNumber("Enter Account Number: ");

        int index = findAccount(number);

        if (index == -1) {
            cout << "Account Not Found!\n";
            return;
        }

        cout << "\nAccount Holder: "
             << accounts[index].getHolderName();

        cout << "\nCurrent Balance: Rs. "
             << fixed << setprecision(2)
             << accounts[index].getBalance() << endl;
    }

    // =====================================
    // SEARCH ACCOUNT
    // =====================================

    void searchAccount() {
        int number = readNumber("Enter Account Number: ");

        int index = findAccount(number);

        if (index == -1) {
            cout << "Account Not Found!\n";
            return;
        }

        accounts[index].display();
    }

    // =====================================
    // DISPLAY ALL ACCOUNTS
    // =====================================

    void displayAllAccounts() {
        if (accounts.empty()) {
            cout << "No Accounts Available!\n";
            return;
        }

        cout << "\n========== ALL ACCOUNTS ==========\n";

        for (int i = 0; i < accounts.size(); i++) {
            accounts[i].display();
        }
    }

    // =====================================
    // TRANSACTION HISTORY
    // =====================================

    void transactionHistory() {
        int number = readNumber("Enter Account Number: ");

        if (findAccount(number) == -1) {
            cout << "Account Not Found!\n";
            return;
        }

        bool found = false;

        cout << "\n========== TRANSACTION HISTORY ==========\n";

        for (int i = 0; i < transactions.size(); i++) {

            if (transactions[i].fromAccount == number ||
                transactions[i].toAccount == number) {

                transactions[i].display();
                found = true;
            }
        }

        if (!found) {
            cout << "No Transactions Found!\n";
        }
    }

    // =====================================
    // MAIN MENU
    // =====================================

    void menu() {
        int choice;

        do {
            cout << "\n";
            cout << "====================================\n";
            cout << "       BANKING MANAGEMENT SYSTEM    \n";
            cout << "====================================\n";

            cout << "1. Create Account\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Transfer Money\n";
            cout << "5. Check Balance\n";
            cout << "6. Search Account\n";
            cout << "7. Display All Accounts\n";
            cout << "8. Transaction History\n";
            cout << "0. Exit\n";

            cout << "====================================\n";

            choice = readNumber("Enter Your Choice: ");

            switch (choice) {
                case 1:
                    createAccount();
                    break;

                case 2:
                    depositMoney();
                    break;

                case 3:
                    withdrawMoney();
                    break;

                case 4:
                    transferMoney();
                    break;

                case 5:
                    checkBalance();
                    break;

                case 6:
                    searchAccount();
                    break;

                case 7:
                    displayAllAccounts();
                    break;

                case 8:
                    transactionHistory();
                    break;

                case 0:
                    cout << "\nThank You For Using Our Banking System!\n";
                    break;

                default:
                    cout << "\nInvalid Choice! Try Again.\n";
            }

        } while (choice != 0);
    }
};

// =====================================
// MAIN FUNCTION
// =====================================

int main() {
    Bank bank;

    cout << "\nWelcome to Banking Management System!\n";

    bank.menu();

    return 0;
}
