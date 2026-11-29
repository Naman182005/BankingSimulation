#ifndef AUTHENTICATION_H
#define AUTHENTICATION_H

#include <string>

class Bank;
class Account;

class Authentication
{
private:
    Bank& bank;

public:
    static constexpr int MAX_ATTEMPTS = 3;

    explicit Authentication(Bank& bankReference);

    static std::string hashPin(const std::string& pin, int accountNumber);
    static bool isValidPinFormat(const std::string& pin);

    Account& loginUser(int accountNumber, const std::string& pin);
    bool verifyAdmin(const std::string& username, const std::string& password) const;
};

#endif
