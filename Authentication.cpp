#include "Authentication.h"

#include "Account.h"
#include "Bank.h"

#include <cctype>

namespace
{
    const std::string ADMIN_USERNAME = "admin";
    const std::string ADMIN_PASSWORD = "admin123";
}

Authentication::Authentication(Bank& bankReference)
    : bank(bankReference)
{
}

std::string Authentication::hashPin(const std::string& pin, int accountNumber)
{
    std::string salted = std::to_string(accountNumber) + ":" + pin + ":bank";
    unsigned long long hash = 14695981039346656037ULL;
    for (char character : salted)
    {
        hash ^= static_cast<unsigned char>(character);
        hash *= 1099511628211ULL;
    }
    return std::to_string(hash);
}

bool Authentication::isValidPinFormat(const std::string& pin)
{
    if (pin.size() != 4)
    {
        return false;
    }
    for (char character : pin)
    {
        if (!std::isdigit(static_cast<unsigned char>(character)))
        {
            return false;
        }
    }
    return true;
}

Account& Authentication::loginUser(int accountNumber, const std::string& pin)
{
    Account* account = bank.findAccount(accountNumber);
    if (account == nullptr)
    {
        throw BankException("Account not found.");
    }

    if (account->getStatus() == AccountStatus::Blocked)
    {
        throw BankException("This account has been blocked by the bank. Please contact the administrator.");
    }

    if (account->getStatus() == AccountStatus::Locked)
    {
        throw BankException("This account is locked after too many incorrect PIN attempts. "
                            "Please contact the administrator.");
    }

    if (account->getPinHash() != hashPin(pin, accountNumber))
    {
        account->registerFailedAttempt();
        int remaining = MAX_ATTEMPTS - account->getFailedAttempts();

        if (remaining <= 0)
        {
            account->setStatus(AccountStatus::Locked);
            bank.saveAccounts();
            throw BankException("Incorrect PIN. Your account has been locked for security reasons.");
        }

        bank.saveAccounts();
        throw BankException("Incorrect PIN. " + std::to_string(remaining) + " attempt(s) remaining.");
    }

    if (account->getFailedAttempts() > 0)
    {
        account->resetFailedAttempts();
        bank.saveAccounts();
    }
    return *account;
}

bool Authentication::verifyAdmin(const std::string& username, const std::string& password) const
{
    return username == ADMIN_USERNAME && password == ADMIN_PASSWORD;
}
