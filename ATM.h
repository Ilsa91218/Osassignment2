#pragma once
#pragma once
#include "Bank.h"

class ATM {
private:
    Bank* bank;

public:
    ATM(Bank* ptrBank) { bank = ptrBank; }
    void Run();
};
