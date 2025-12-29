#include "Account.h"
#include <iostream>
#include <thread>
#include <memory>
using namespace std;

void RunATM(bool useSemaphore)
{
    int cardNo, pin;
    cout << "\n=== ATM Demo (" << (useSemaphore ? "Semaphore Enabled" : "No Semaphore") << ") ===\n";
    cout << "Enter card number: ";
    cin >> cardNo;
    cout << "Enter PIN: ";
    cin >> pin;

    auto acc = make_unique<Account>(cardNo, pin, useSemaphore);

    int enteredPin;
    bool pinCorrect = false;
    do {
        cout << "Enter PIN to authorize withdrawals: ";
        cin >> enteredPin;
        if (acc->VerifyPin(enteredPin)) pinCorrect = true;
        else cout << "Incorrect PIN. Try again.\n";
    } while (!pinCorrect);

    double deposit;
    do {
        cout << "Enter initial deposit (500 - 50,000): ";
        cin >> deposit;
        if (deposit < 500 || deposit > 50000) cout << "Invalid deposit! Try again.\n";
    } while (deposit < 500 || deposit > 50000);
    acc->Deposit(deposit);

    double w1, w2;
    do {
        cout << "Enter first withdrawal amount (500 - 50,000): ";
        cin >> w1;
        if (w1 < 500 || w1 > 50000) cout << "Invalid amount! Try again.\n";
    } while (w1 < 500 || w1 > 50000);

    do {
        cout << "Enter second withdrawal amount (500 - 50,000): ";
        cin >> w2;
        if (w2 < 500 || w2 > 50000) cout << "Invalid amount! Try again.\n";
    } while (w2 < 500 || w2 > 50000);

    cout << "\nProcessing withdrawals "
        << (useSemaphore ? "with semaphore...\n\n" : "without semaphore...\n\n");

    thread t1([&] { acc->Withdraw(w1); });
    thread t2([&] { acc->Withdraw(w2); });

    t1.join();
    t2.join();

    cout << "\nFinal balance: " << acc->GetBalance() << '\n';
    acc->PrintTransactionLog();
}

int main()
{
    while (true)
    {
        cout << "\n=== ATM Race Condition Demo Menu ===\n";
        cout << "1. Run WITHOUT semaphore (race condition demo)\n";
        cout << "2. Run WITH semaphore (race condition handled)\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        int choice;
        cin >> choice;
        if (choice == 1) RunATM(false);
        else if (choice == 2) RunATM(true);
        else if (choice == 3) break;
        else cout << "Invalid choice! Try again.\n";
    }
    return 0;
}