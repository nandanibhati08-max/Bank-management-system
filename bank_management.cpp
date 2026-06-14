#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class BankAccount
{
public:
    int accountNo;
    string name;
    float balance;

    void createAccount()
    {
        cout << "\nEnter Account Number: ";
        cin >> accountNo;
        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        ofstream file("bankdata.txt", ios::app);
        file << accountNo << "|" << name << "|" << balance << endl;
        file.close();

        cout << "\nAccount Created Successfully!\n";
    }

    void displayAccounts()
    {
        ifstream file("bankdata.txt");
        string line;

        cout << "\n===== ACCOUNT RECORDS =====\n";

        while (getline(file, line))
        {
            cout << line << endl;
        }

        file.close();
    }

    void checkBalance()
    {
        int acc;
        cout << "\nEnter Account Number: ";
        cin >> acc;

        ifstream file("bankdata.txt");
        string line;
        bool found = false;

        while (getline(file, line))
        {
            size_t pos1 = line.find("|");
            int account = stoi(line.substr(0, pos1));

            if (account == acc)
            {
                cout << "\nRecord Found:\n";
                cout << line << endl;
                found = true;
                break;
            }
        }

        if (!found)
            cout << "\nAccount Not Found!\n";

        file.close();
    }
};

int main()
{
    BankAccount bank;
    int choice;

    do
    {
        cout << "\n\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Display Accounts";
        cout << "\n3. Check Balance";
        cout << "\n4. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            bank.createAccount();
            break;

        case 2:
            bank.displayAccounts();
            break;

        case 3:
            bank.checkBalance();
            break;

        case 4:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}