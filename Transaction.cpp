#include "Transaction.h"

#include "Account.h"

#include <ctime>
#include <iomanip>
#include <iostream>

Transaction::Transaction(int transactionId, int account, TransactionType transactionType,
                         double transactionAmount, double balance, int related)
    : id(transactionId),
      accountNumber(account),
      type(transactionType),
      amount(transactionAmount),
      balanceAfter(balance),
      timestamp(currentTimestamp()),
      relatedAccount(related)
{
}

Transaction::Transaction(int transactionId, int account, TransactionType transactionType,
                         double transactionAmount, double balance, const std::string& time, int related)
    : id(transactionId),
      accountNumber(account),
      type(transactionType),
      amount(transactionAmount),
      balanceAfter(balance),
      timestamp(time),
      relatedAccount(related)
{
}

std::string Transaction::currentTimestamp()
{
    std::time_t now = std::time(nullptr);
    std::tm* localTime = std::localtime(&now);
    if (localTime == nullptr)
    {
        return "unknown";
    }
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localTime);
    return buffer;
}

int Transaction::getId() const
{
    return id;
}

int Transaction::getAccountNumber() const
{
    return accountNumber;
}

TransactionType Transaction::getType() const
{
    return type;
}

double Transaction::getAmount() const
{
    return amount;
}

double Transaction::getBalanceAfter() const
{
    return balanceAfter;
}

const std::string& Transaction::getTimestamp() const
{
    return timestamp;
}

int Transaction::getRelatedAccount() const
{
    return relatedAccount;
}

bool Transaction::isDebit() const
{
    return type == TransactionType::Withdrawal || type == TransactionType::TransferSent;
}

void Transaction::printHeader()
{
    std::cout << std::left << std::setw(6) << "ID" << std::setw(9) << "Account" << std::setw(21) << "Date & Time"
              << std::setw(19) << "Type" << std::right << std::setw(13) << "Amount" << std::setw(14)
              << "Balance" << std::setw(9) << "Related" << "\n";
    std::cout << std::string(91, '-') << "\n";
}

void Transaction::print() const
{
    std::string signedAmount = (isDebit() ? "-" : "+") + formatAmount(amount);
    std::string related = (relatedAccount == 0) ? "-" : std::to_string(relatedAccount);

    std::cout << std::left << std::setw(6) << id << std::setw(9) << accountNumber << std::setw(21) << timestamp
              << std::setw(19) << typeName(type) << std::right << std::setw(13) << signedAmount
              << std::setw(14) << formatAmount(balanceAfter) << std::setw(9) << related << "\n";
}

std::string Transaction::typeName(TransactionType transactionType)
{
    switch (transactionType)
    {
    case TransactionType::OpeningDeposit:
        return "Opening Deposit";
    case TransactionType::Deposit:
        return "Deposit";
    case TransactionType::Withdrawal:
        return "Withdrawal";
    case TransactionType::TransferSent:
        return "Transfer Sent";
    case TransactionType::TransferReceived:
        return "Transfer Received";
    case TransactionType::Interest:
        return "Interest Credit";
    }
    return "Unknown";
}

bool Transaction::parseType(const std::string& name, TransactionType& transactionType)
{
    for (TransactionType candidate : allTypes())
    {
        if (typeName(candidate) == name)
        {
            transactionType = candidate;
            return true;
        }
    }
    return false;
}

const std::vector<TransactionType>& Transaction::allTypes()
{
    static const std::vector<TransactionType> types = {
        TransactionType::OpeningDeposit, TransactionType::Deposit,          TransactionType::Withdrawal,
        TransactionType::TransferSent,   TransactionType::TransferReceived, TransactionType::Interest};
    return types;
}
