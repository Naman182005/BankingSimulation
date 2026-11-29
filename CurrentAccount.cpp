#include "CurrentAccount.h"

CurrentAccount::CurrentAccount(int number, const std::string& name, const std::string& hashedPin,
                               double openingBalance)
    : Account(number, name, hashedPin, openingBalance)
{
}

CurrentAccount::CurrentAccount(int number, const std::string& name, const std::string& hashedPin,
                               double currentBalance, AccountStatus currentStatus, int attempts)
    : Account(number, name, hashedPin, currentBalance, currentStatus, attempts)
{
}

void CurrentAccount::withdraw(double amount)
{
    checkFundsAvailable(amount);
    if (amount > WITHDRAWAL_LIMIT)
    {
        throw BankException("A current account allows at most " + formatMoney(WITHDRAWAL_LIMIT) +
                            " per withdrawal or transfer.");
    }
    Account::withdraw(amount);
}

AccountType CurrentAccount::getType() const
{
    return AccountType::Current;
}

std::string CurrentAccount::getTypeName() const
{
    return "Current";
}

double CurrentAccount::getMinimumBalance() const
{
    return MINIMUM_BALANCE;
}

double CurrentAccount::getWithdrawalLimit() const
{
    return WITHDRAWAL_LIMIT;
}
