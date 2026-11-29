#include "Bank.h"

#include "Authentication.h"
#include "CurrentAccount.h"
#include "SavingsAccount.h"

#include <algorithm>
#include <cctype>
#include <iterator>
#include <memory>
#include <numeric>

namespace
{
    const int FIRST_ACCOUNT_NUMBER = 100001;

    std::string toLowerCase(std::string text)
    {
        for (char& character : text)
        {
            character = static_cast<char>(std::tolower(static_cast<unsigned char>(character)));
        }
        return text;
    }
}

Bank::Bank()
    : fileManager("data"),
      nextTransactionId(1)
{
    fileManager.loadAccounts(accounts);
    fileManager.loadTransactions(transactions);

    if (!transactions.empty())
    {
        auto latest = std::max_element(transactions.begin(), transactions.end(),
                                       [](const Transaction& first, const Transaction& second)
                                       { return first.getId() < second.getId(); });
        nextTransactionId = latest->getId() + 1;
    }
}

Bank::~Bank()
{
    fileManager.saveAccounts(accounts);
}

int Bank::generateAccountNumber() const
{
    if (accounts.empty())
    {
        return FIRST_ACCOUNT_NUMBER;
    }
    return accounts.rbegin()->first + 1;
}

void Bank::recordTransaction(int accountNumber, TransactionType type, double amount, double balanceAfter,
                             int relatedAccount)
{
    Transaction transaction(nextTransactionId, accountNumber, type, amount, balanceAfter, relatedAccount);
    ++nextTransactionId;
    transactions.push_back(transaction);

    if (!fileManager.appendTransaction(transaction))
    {
        throw BankException("The transaction was completed but could not be written to the transaction file.");
    }
}

int Bank::createAccount(const std::string& name, AccountType type, const std::string& pin, double openingDeposit)
{
    if (!Authentication::isValidPinFormat(pin))
    {
        throw BankException("The PIN must contain exactly 4 digits.");
    }
    if (openingDeposit <= 0)
    {
        throw BankException("Amount must be greater than zero.");
    }

    int number = generateAccountNumber();
    std::string hashedPin = Authentication::hashPin(pin, number);

    std::unique_ptr<Account> account;
    if (type == AccountType::Savings)
    {
        account = std::make_unique<SavingsAccount>(number, name, hashedPin, openingDeposit);
    }
    else
    {
        account = std::make_unique<CurrentAccount>(number, name, hashedPin, openingDeposit);
    }

    if (account->getBalance() < account->getMinimumBalance())
    {
        throw BankException("The opening deposit for a " + account->getTypeName() + " account must be at least " +
                            formatMoney(account->getMinimumBalance()) + ".");
    }

    double openingBalance = account->getBalance();
    accounts[number] = std::move(account);

    saveAccounts();
    recordTransaction(number, TransactionType::OpeningDeposit, openingBalance, openingBalance, 0);
    return number;
}

Account* Bank::findAccount(int accountNumber)
{
    auto found = accounts.find(accountNumber);
    if (found == accounts.end())
    {
        return nullptr;
    }
    return found->second.get();
}

const Account* Bank::findAccount(int accountNumber) const
{
    auto found = accounts.find(accountNumber);
    if (found == accounts.end())
    {
        return nullptr;
    }
    return found->second.get();
}

void Bank::deposit(Account& account, double amount)
{
    account.deposit(amount);
    saveAccounts();
    recordTransaction(account.getAccountNumber(), TransactionType::Deposit, roundMoney(amount),
                      account.getBalance(), 0);
}

void Bank::withdraw(Account& account, double amount)
{
    account.withdraw(amount);
    saveAccounts();
    recordTransaction(account.getAccountNumber(), TransactionType::Withdrawal, roundMoney(amount),
                      account.getBalance(), 0);
}

void Bank::transfer(Account& sender, int receiverNumber, double amount)
{
    if (amount <= 0)
    {
        throw BankException("Amount must be greater than zero.");
    }
    if (receiverNumber == sender.getAccountNumber())
    {
        throw BankException("You cannot transfer money to your own account.");
    }

    Account* receiver = findAccount(receiverNumber);
    if (receiver == nullptr)
    {
        throw BankException("The receiver account does not exist.");
    }
    if (!receiver->isActive())
    {
        throw BankException("The receiver account is currently not accepting transfers.");
    }

    sender.withdraw(amount);
    receiver->deposit(amount);
    saveAccounts();

    double transferred = roundMoney(amount);
    recordTransaction(sender.getAccountNumber(), TransactionType::TransferSent, transferred,
                      sender.getBalance(), receiverNumber);
    recordTransaction(receiverNumber, TransactionType::TransferReceived, transferred, receiver->getBalance(),
                      sender.getAccountNumber());
}

void Bank::changePin(Account& account, const std::string& oldPin, const std::string& newPin)
{
    int number = account.getAccountNumber();

    if (Authentication::hashPin(oldPin, number) != account.getPinHash())
    {
        throw BankException("The current PIN you entered is incorrect.");
    }
    if (!Authentication::isValidPinFormat(newPin))
    {
        throw BankException("The new PIN must contain exactly 4 digits.");
    }
    if (oldPin == newPin)
    {
        throw BankException("The new PIN must be different from the current PIN.");
    }

    account.setPinHash(Authentication::hashPin(newPin, number));
    saveAccounts();
}

void Bank::blockAccount(int accountNumber)
{
    Account* account = findAccount(accountNumber);
    if (account == nullptr)
    {
        throw BankException("Account not found.");
    }
    if (account->getStatus() == AccountStatus::Blocked)
    {
        throw BankException("This account is already blocked.");
    }

    account->setStatus(AccountStatus::Blocked);
    saveAccounts();
}

void Bank::unblockAccount(int accountNumber)
{
    Account* account = findAccount(accountNumber);
    if (account == nullptr)
    {
        throw BankException("Account not found.");
    }
    if (account->getStatus() == AccountStatus::Active)
    {
        throw BankException("This account is already active.");
    }

    account->setStatus(AccountStatus::Active);
    account->resetFailedAttempts();
    saveAccounts();
}

int Bank::applyMonthlyInterest()
{
    int creditedAccounts = 0;

    for (auto& entry : accounts)
    {
        Account& account = *entry.second;
        if (!account.isActive())
        {
            continue;
        }

        double interest = account.calculateMonthlyInterest();
        if (interest > 0)
        {
            account.deposit(interest);
            recordTransaction(account.getAccountNumber(), TransactionType::Interest, interest,
                              account.getBalance(), 0);
            ++creditedAccounts;
        }
    }

    if (creditedAccounts > 0)
    {
        saveAccounts();
    }
    return creditedAccounts;
}

void Bank::saveAccounts() const
{
    if (!fileManager.saveAccounts(accounts))
    {
        throw BankException("Account data could not be saved to the data folder.");
    }
}

std::vector<const Account*> Bank::getSortedAccounts(SortOrder order) const
{
    std::vector<const Account*> list;
    for (const auto& entry : accounts)
    {
        list.push_back(entry.second.get());
    }

    if (order == SortOrder::ByBalanceDescending)
    {
        std::stable_sort(list.begin(), list.end(),
                         [](const Account* first, const Account* second)
                         { return first->getBalance() > second->getBalance(); });
    }
    else if (order == SortOrder::ByName)
    {
        std::stable_sort(list.begin(), list.end(),
                         [](const Account* first, const Account* second)
                         { return toLowerCase(first->getHolderName()) < toLowerCase(second->getHolderName()); });
    }
    return list;
}

std::vector<Transaction> Bank::getTransactions(int accountNumber) const
{
    std::vector<Transaction> result;
    std::copy_if(transactions.begin(), transactions.end(), std::back_inserter(result),
                 [accountNumber](const Transaction& transaction)
                 { return transaction.getAccountNumber() == accountNumber; });
    return result;
}

const std::vector<Transaction>& Bank::getTransactions() const
{
    return transactions;
}

int Bank::getTotalAccounts() const
{
    return static_cast<int>(accounts.size());
}

double Bank::getTotalBalance() const
{
    return std::accumulate(accounts.begin(), accounts.end(), 0.0,
                           [](double total, const AccountMap::value_type& entry)
                           { return total + entry.second->getBalance(); });
}

int Bank::countByType(AccountType type) const
{
    return static_cast<int>(std::count_if(accounts.begin(), accounts.end(),
                                          [type](const AccountMap::value_type& entry)
                                          { return entry.second->getType() == type; }));
}

int Bank::countByStatus(AccountStatus status) const
{
    return static_cast<int>(std::count_if(accounts.begin(), accounts.end(),
                                          [status](const AccountMap::value_type& entry)
                                          { return entry.second->getStatus() == status; }));
}

const Account* Bank::getRichestAccount() const
{
    if (accounts.empty())
    {
        return nullptr;
    }

    auto richest = std::max_element(accounts.begin(), accounts.end(),
                                    [](const AccountMap::value_type& first, const AccountMap::value_type& second)
                                    { return first.second->getBalance() < second.second->getBalance(); });
    return richest->second.get();
}

std::unordered_map<std::string, int> Bank::countTransactionsByType() const
{
    std::unordered_map<std::string, int> counts;
    for (const Transaction& transaction : transactions)
    {
        ++counts[Transaction::typeName(transaction.getType())];
    }
    return counts;
}
