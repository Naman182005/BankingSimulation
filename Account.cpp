#include "Account.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>

BankException::BankException(const std::string& message)
    : std::runtime_error(message)
{
}

double roundMoney(double amount)
{
    return std::round(amount * 100.0) / 100.0;
}

std::string formatAmount(double amount)
{
    std::ostringstream text;
    text << std::fixed << std::setprecision(2) << amount;
    return text.str();
}

std::string formatMoney(double amount)
{
    return "Rs. " + formatAmount(amount);
}

Account::Account(int number, const std::string& name, const std::string& hashedPin, double openingBalance)
    : accountNumber(number),
      holderName(name),
      pinHash(hashedPin),
      balance(roundMoney(openingBalance)),
      status(AccountStatus::Active),
      failedAttempts(0)
{
}

Account::Account(int number, const std::string& name, const std::string& hashedPin, double currentBalance,
                 AccountStatus currentStatus, int attempts)
    : accountNumber(number),
      holderName(name),
      pinHash(hashedPin),
      balance(roundMoney(currentBalance)),
      status(currentStatus),
      failedAttempts(attempts)
{
}

Account::~Account()
{
}

int Account::getAccountNumber() const
{
    return accountNumber;
}

const std::string& Account::getHolderName() const
{
    return holderName;
}

const std::string& Account::getPinHash() const
{
    return pinHash;
}

double Account::getBalance() const
{
    return balance;
}

AccountStatus Account::getStatus() const
{
    return status;
}

int Account::getFailedAttempts() const
{
    return failedAttempts;
}

void Account::setPinHash(const std::string& newPinHash)
{
    pinHash = newPinHash;
}

void Account::setStatus(AccountStatus newStatus)
{
    status = newStatus;
}

void Account::registerFailedAttempt()
{
    ++failedAttempts;
}

void Account::resetFailedAttempts()
{
    failedAttempts = 0;
}

bool Account::isActive() const
{
    return status == AccountStatus::Active;
}

void Account::deposit(double amount)
{
    if (amount <= 0)
    {
        throw BankException("Amount must be greater than zero.");
    }
    balance = roundMoney(balance + amount);
}

void Account::checkFundsAvailable(double amount) const
{
    if (amount <= 0)
    {
        throw BankException("Amount must be greater than zero.");
    }
    if (roundMoney(balance - amount) < 0)
    {
        throw BankException("Insufficient balance. Available balance is " + formatMoney(balance) + ".");
    }
}

void Account::withdraw(double amount)
{
    checkFundsAvailable(amount);

    double remaining = roundMoney(balance - amount);
    if (remaining < getMinimumBalance())
    {
        double maximumAllowed = roundMoney(balance - getMinimumBalance());
        if (maximumAllowed < 0)
        {
            maximumAllowed = 0;
        }
        throw BankException("This would take the balance below the minimum balance of " +
                            formatMoney(getMinimumBalance()) + ". You can withdraw up to " +
                            formatMoney(maximumAllowed) + ".");
    }

    balance = remaining;
}

double Account::calculateMonthlyInterest() const
{
    return 0.0;
}

void Account::displayDetails() const
{
    std::cout << std::left;
    std::cout << std::setw(20) << "Account Number" << ": " << accountNumber << "\n";
    std::cout << std::setw(20) << "Account Holder" << ": " << holderName << "\n";
    std::cout << std::setw(20) << "Account Type" << ": " << getTypeName() << "\n";
    std::cout << std::setw(20) << "Account Status" << ": " << statusName(status) << "\n";
    std::cout << std::setw(20) << "Current Balance" << ": " << formatMoney(balance) << "\n";
    std::cout << std::setw(20) << "Minimum Balance" << ": " << formatMoney(getMinimumBalance()) << "\n";
    std::cout << std::setw(20) << "Withdrawal Limit" << ": " << formatMoney(getWithdrawalLimit()) << "\n";

    double interest = calculateMonthlyInterest();
    if (interest > 0)
    {
        std::cout << std::setw(20) << "Monthly Interest" << ": " << formatMoney(interest) << " (estimated)\n";
    }
}

void Account::printRowHeader()
{
    std::cout << std::left << std::setw(10) << "Acc No" << std::setw(22) << "Holder Name"
              << std::setw(10) << "Type" << std::right << std::setw(16) << "Balance"
              << "  " << std::left << "Status" << "\n";
    std::cout << std::string(68, '-') << "\n";
}

void Account::displayRow() const
{
    std::string shortName = holderName.substr(0, 20);
    std::cout << std::left << std::setw(10) << accountNumber << std::setw(22) << shortName
              << std::setw(10) << getTypeName() << std::right << std::setw(16) << formatMoney(balance)
              << "  " << std::left << statusName(status) << "\n";
}

std::string Account::statusName(AccountStatus accountStatus)
{
    switch (accountStatus)
    {
    case AccountStatus::Active:
        return "Active";
    case AccountStatus::Blocked:
        return "Blocked";
    case AccountStatus::Locked:
        return "Locked";
    }
    return "Unknown";
}
