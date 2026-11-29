#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <stdexcept>
#include <string>

enum class AccountType
{
    Savings,
    Current
};

enum class AccountStatus
{
    Active,
    Blocked,
    Locked
};

class BankException : public std::runtime_error
{
public:
    explicit BankException(const std::string& message);
};

double roundMoney(double amount);
std::string formatAmount(double amount);
std::string formatMoney(double amount);

class Account
{
protected:
    int accountNumber;
    std::string holderName;
    std::string pinHash;
    double balance;
    AccountStatus status;
    int failedAttempts;

    void checkFundsAvailable(double amount) const;

public:
    Account(int number, const std::string& name, const std::string& hashedPin, double openingBalance);
    Account(int number, const std::string& name, const std::string& hashedPin, double currentBalance,
            AccountStatus currentStatus, int attempts);
    virtual ~Account();

    int getAccountNumber() const;
    const std::string& getHolderName() const;
    const std::string& getPinHash() const;
    double getBalance() const;
    AccountStatus getStatus() const;
    int getFailedAttempts() const;

    void setPinHash(const std::string& newPinHash);
    void setStatus(AccountStatus newStatus);
    void registerFailedAttempt();
    void resetFailedAttempts();
    bool isActive() const;

    void deposit(double amount);
    virtual void withdraw(double amount);
    virtual double calculateMonthlyInterest() const;

    virtual AccountType getType() const = 0;
    virtual std::string getTypeName() const = 0;
    virtual double getMinimumBalance() const = 0;
    virtual double getWithdrawalLimit() const = 0;

    void displayDetails() const;
    void displayRow() const;

    static void printRowHeader();
    static std::string statusName(AccountStatus accountStatus);
};

#endif
