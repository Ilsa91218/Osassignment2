#include "Bank.h"

// Add a new account
void Bank::AddAccount(int accNum) {
    accounts.push_back(std::make_unique<Account>(accNum));
}

// Find an account by account number
Account* Bank::FindAccount(int accNum) {
    for (auto& acc : accounts) {
        if (acc->GetAccountNumber() == accNum)  // use public getter
            return acc.get();

    }
    return nullptr;
}
