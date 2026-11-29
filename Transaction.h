#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include <vector>

enum class TransactionType
{
    OpeningDeposit,
    Deposit,
    Withdrawal,
    TransferSent,
    TransferReceived,
    Interest
};

class Transaction
{
private:
    int id;
    int accountNumber;
    TransactionType type;
    double amount;
    double balanceAfter;
    std::string timestamp;
    int relatedAccount;

    static std::string currentTimestamp();

public:
    Transaction(int transactionId, int account, TransactionType transactionType, double transactionAmount,
                double balance, int related);
    Transaction(int transactionId, int account, TransactionType transactionType, double transactionAmount,
                double balance, const std::string& time, int related);

    int getId() const;
    int getAccountNumber() const;
    TransactionType getType() const;
    double getAmount() const;
    double getBalanceAfter() const;
    const std::string& getTimestamp() const;
    int getRelatedAccount() const;

    bool isDebit() const;
    void print() const;

    static void printHeader();
    static std::string typeName(TransactionType transactionType);
    static bool parseType(const std::string& name, TransactionType& transactionType);
    static const std::vector<TransactionType>& allTypes();
};

#endif
