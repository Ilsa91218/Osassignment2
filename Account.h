#pragma once
#include <semaphore>
#include <vector>
#include <string>
#include <iostream>
#include <thread>
#include <chrono>

class Account {
private:
    int AccountNumber;
    int Pin;
    double Balance;
    std::counting_semaphore<1> sem{ 1 };  // Binary semaphore
    bool useSemaphore = true;
    std::vector<std::string> TransactionLog;

public:
    Account(int accNum, int pin, bool enableSemaphore = true)
        : AccountNumber(accNum), Pin(pin), Balance(0), useSemaphore(enableSemaphore) {}

    Account(int accNum) : AccountNumber(accNum), Pin(0), Balance(0) {}
    Account() : AccountNumber(0), Balance(0) {}

    bool VerifyPin(int entered) const { return entered == Pin; }
    int GetAccountNumber() const { return AccountNumber; }
    double GetBalance() const { return Balance; }

    void Deposit(double amount) {
        if (useSemaphore) sem.acquire();
        if (amount >= 500 && amount <= 50000) {
            Balance += amount;
            TransactionLog.push_back("Deposited: " + std::to_string(amount));
            std::cout << "Deposit of " << amount << " successful. Balance: " << Balance << "\n";
        }
        else {
            TransactionLog.push_back("FAILED Deposit: " + std::to_string(amount));
            std::cout << "Deposit must be between 500 and 50,000.\n";
        }
        if (useSemaphore) sem.release();
    }

    bool Withdraw(double amount) {
        try {
            if (useSemaphore) sem.acquire();

            bool success = false;

            // Artificial delay to show race condition clearly
            std::this_thread::sleep_for(std::chrono::milliseconds(100));

            if (amount < 500 || amount > 50000) {
                TransactionLog.push_back("FAILED Withdraw (invalid range): " + std::to_string(amount));
                std::cout << "Withdrawal must be between 500 and 50,000.\n";
            }
            else if (amount > Balance) {
                TransactionLog.push_back("FAILED Withdraw (insufficient funds): " + std::to_string(amount));
                std::cout << "Insufficient balance for withdrawal of " << amount << ". Balance: " << Balance << "\n";
            }
            else {
                Balance -= amount;
                success = true;
                TransactionLog.push_back("Withdrew: " + std::to_string(amount));
                std::cout << "Withdrawal of " << amount << " successful. Balance: " << Balance << "\n";
            }

            if (useSemaphore) sem.release();
            return success;
        }
        catch (const std::exception& e) {
            if (useSemaphore) sem.release();
            std::cout << "Exception in Withdraw: " << e.what() << "\n";
            return false;
        }
        catch (...) {
            if (useSemaphore) sem.release();
            std::cout << "Unknown exception in Withdraw.\n";
            return false;
        }
    }

    void PrintTransactionLog() const {
        std::cout << "\n--- Transaction Log ---\n";
        for (const auto& t : TransactionLog) std::cout << t << "\n";
    }
};
