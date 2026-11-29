#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H

#include "Account.h"

class SavingsAccount : public Account
{
public:
    static constexpr double MINIMUM_BALANCE = 500.0;
    static constexpr double INTEREST_RATE = 0.04;
    static constexpr double WITHDRAWAL_LIMIT = 25000.0;

    SavingsAccount(int number, const std::string& name, const std::string& hashedPin, double openingBalance);
    SavingsAccount(int number, const std::string& name, const std::string& hashedPin, double currentBalance,
                   AccountStatus currentStatus, int attempts);

    void withdraw(double amount) override;
    double calculateMonthlyInterest() const override;

    AccountType getType() const override;
    std::string getTypeName() const override;
    double getMinimumBalance() const override;
    double getWithdrawalLimit() const override;
};

#endif
