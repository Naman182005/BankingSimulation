#include "SavingsAccount.h"

SavingsAccount::SavingsAccount(int number, const std::string& name, const std::string& hashedPin,
                               double openingBalance)
    : Account(number, name, hashedPin, openingBalance)
{
}

SavingsAccount::SavingsAccount(int number, const std::string& name, const std::string& hashedPin,
                               double currentBalance, AccountStatus currentStatus, int attempts)
    : Account(number, name, hashedPin, currentBalance, currentStatus, attempts)
{
}

void SavingsAccount::withdraw(double amount)
{
    checkFundsAvailable(amount);
    if (amount > WITHDRAWAL_LIMIT)
    {
        throw BankException("A savings account allows at most " + formatMoney(WITHDRAWAL_LIMIT) +
                            " per withdrawal or transfer.");
    }
    Account::withdraw(amount);
}

double SavingsAccount::calculateMonthlyInterest() const
{
    return roundMoney(balance * INTEREST_RATE / 12.0);
}

AccountType SavingsAccount::getType() const
{
    return AccountType::Savings;
}

std::string SavingsAccount::getTypeName() const
{
    return "Savings";
}

double SavingsAccount::getMinimumBalance() const
{
    return MINIMUM_BALANCE;
}

double SavingsAccount::getWithdrawalLimit() const
{
    return WITHDRAWAL_LIMIT;
}
