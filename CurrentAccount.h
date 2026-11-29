#ifndef CURRENTACCOUNT_H
#define CURRENTACCOUNT_H

#include "Account.h"

class CurrentAccount : public Account
{
public:
    static constexpr double MINIMUM_BALANCE = 1000.0;
    static constexpr double WITHDRAWAL_LIMIT = 100000.0;

    CurrentAccount(int number, const std::string& name, const std::string& hashedPin, double openingBalance);
    CurrentAccount(int number, const std::string& name, const std::string& hashedPin, double currentBalance,
                   AccountStatus currentStatus, int attempts);

    void withdraw(double amount) override;

    AccountType getType() const override;
    std::string getTypeName() const override;
    double getMinimumBalance() const override;
    double getWithdrawalLimit() const override;
};

#endif
