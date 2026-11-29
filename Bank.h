#ifndef BANK_H
#define BANK_H

#include <string>
#include <unordered_map>
#include <vector>

#include "Account.h"
#include "FileManager.h"
#include "Transaction.h"

enum class SortOrder
{
    ByAccountNumber,
    ByBalanceDescending,
    ByName
};

class Bank
{
private:
    AccountMap accounts;
    std::vector<Transaction> transactions;
    FileManager fileManager;
    int nextTransactionId;

    int generateAccountNumber() const;
    void recordTransaction(int accountNumber, TransactionType type, double amount, double balanceAfter,
                           int relatedAccount);

public:
    Bank();
    ~Bank();

    int createAccount(const std::string& name, AccountType type, const std::string& pin, double openingDeposit);

    Account* findAccount(int accountNumber);
    const Account* findAccount(int accountNumber) const;

    void deposit(Account& account, double amount);
    void withdraw(Account& account, double amount);
    void transfer(Account& sender, int receiverNumber, double amount);
    void changePin(Account& account, const std::string& oldPin, const std::string& newPin);

    void blockAccount(int accountNumber);
    void unblockAccount(int accountNumber);
    int applyMonthlyInterest();

    void saveAccounts() const;

    std::vector<const Account*> getSortedAccounts(SortOrder order) const;
    std::vector<Transaction> getTransactions(int accountNumber) const;
    const std::vector<Transaction>& getTransactions() const;

    int getTotalAccounts() const;
    double getTotalBalance() const;
    int countByType(AccountType type) const;
    int countByStatus(AccountStatus status) const;
    const Account* getRichestAccount() const;
    std::unordered_map<std::string, int> countTransactionsByType() const;
};

#endif
