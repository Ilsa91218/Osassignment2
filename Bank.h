#pragma once
#include "Account.h"
#include <vector>
#include <memory>

class Bank {
private:
    std::vector<std::unique_ptr<Account>> accounts;

public:
    void AddAccount(int accNum);             // Declaration only
    Account* FindAccount(int accNum);        // Declaration only
};
