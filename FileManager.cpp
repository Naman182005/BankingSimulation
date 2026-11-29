#include "FileManager.h"

#include "CurrentAccount.h"
#include "SavingsAccount.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <system_error>

namespace
{
    std::vector<std::string> splitFields(const std::string& line)
    {
        std::vector<std::string> fields;
        std::string field;
        std::istringstream stream(line);
        while (std::getline(stream, field, '|'))
        {
            fields.push_back(field);
        }
        return fields;
    }

    std::string removeLineEnding(std::string line)
    {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n'))
        {
            line.pop_back();
        }
        return line;
    }

    bool parseStatus(const std::string& text, AccountStatus& status)
    {
        if (text == "Active")
        {
            status = AccountStatus::Active;
            return true;
        }
        if (text == "Blocked")
        {
            status = AccountStatus::Blocked;
            return true;
        }
        if (text == "Locked")
        {
            status = AccountStatus::Locked;
            return true;
        }
        return false;
    }

    std::unique_ptr<Account> parseAccount(const std::string& line)
    {
        std::vector<std::string> fields = splitFields(line);
        if (fields.size() != 7)
        {
            throw std::invalid_argument("wrong number of fields");
        }

        int number = std::stoi(fields[0]);
        double balance = std::stod(fields[4]);
        int attempts = std::stoi(fields[6]);
        AccountStatus status = AccountStatus::Active;

        if (!parseStatus(fields[5], status))
        {
            throw std::invalid_argument("unknown status");
        }
        if (number <= 0 || balance < 0 || attempts < 0)
        {
            throw std::invalid_argument("invalid value");
        }

        if (fields[1] == "Savings")
        {
            return std::make_unique<SavingsAccount>(number, fields[2], fields[3], balance, status, attempts);
        }
        if (fields[1] == "Current")
        {
            return std::make_unique<CurrentAccount>(number, fields[2], fields[3], balance, status, attempts);
        }
        throw std::invalid_argument("unknown account type");
    }

    std::string accountToLine(const Account& account)
    {
        std::ostringstream line;
        line << account.getAccountNumber() << '|' << account.getTypeName() << '|' << account.getHolderName()
             << '|' << account.getPinHash() << '|' << formatAmount(account.getBalance()) << '|'
             << Account::statusName(account.getStatus()) << '|' << account.getFailedAttempts();
        return line.str();
    }

    Transaction parseTransaction(const std::string& line)
    {
        std::vector<std::string> fields = splitFields(line);
        if (fields.size() != 7)
        {
            throw std::invalid_argument("wrong number of fields");
        }

        int id = std::stoi(fields[0]);
        int accountNumber = std::stoi(fields[1]);
        TransactionType type = TransactionType::Deposit;
        if (!Transaction::parseType(fields[2], type))
        {
            throw std::invalid_argument("unknown transaction type");
        }
        double amount = std::stod(fields[3]);
        double balanceAfter = std::stod(fields[4]);
        int related = std::stoi(fields[6]);

        return Transaction(id, accountNumber, type, amount, balanceAfter, fields[5], related);
    }

    std::string transactionToLine(const Transaction& transaction)
    {
        std::ostringstream line;
        line << transaction.getId() << '|' << transaction.getAccountNumber() << '|'
             << Transaction::typeName(transaction.getType()) << '|' << formatAmount(transaction.getAmount())
             << '|' << formatAmount(transaction.getBalanceAfter()) << '|' << transaction.getTimestamp() << '|'
             << transaction.getRelatedAccount();
        return line.str();
    }
}

FileManager::FileManager(const std::string& directory)
    : accountsPath(directory + "/accounts.txt"),
      transactionsPath(directory + "/transactions.txt")
{
    std::error_code error;
    std::filesystem::create_directories(directory, error);
}

bool FileManager::writeLines(const std::string& path, const std::vector<std::string>& lines) const
{
    std::string temporaryPath = path + ".tmp";
    {
        std::ofstream file(temporaryPath, std::ios::trunc);
        if (!file.is_open())
        {
            return false;
        }
        for (const std::string& line : lines)
        {
            file << line << "\n";
        }
        file.flush();
        if (!file.good())
        {
            return false;
        }
    }

    std::error_code error;
    std::filesystem::rename(temporaryPath, path, error);
    return !error;
}

void FileManager::loadAccounts(AccountMap& accounts) const
{
    std::ifstream file(accountsPath);
    if (!file.is_open())
    {
        return;
    }

    std::string line;
    while (std::getline(file, line))
    {
        line = removeLineEnding(line);
        if (line.empty())
        {
            continue;
        }

        try
        {
            std::unique_ptr<Account> account = parseAccount(line);
            int number = account->getAccountNumber();
            if (accounts.count(number) > 0)
            {
                std::cerr << "Warning: duplicate account " << number << " ignored in " << accountsPath << "\n";
                continue;
            }
            accounts[number] = std::move(account);
        }
        catch (const std::exception&)
        {
            std::cerr << "Warning: skipped an invalid record in " << accountsPath << "\n";
        }
    }
}

bool FileManager::saveAccounts(const AccountMap& accounts) const
{
    std::vector<std::string> lines;
    for (const auto& entry : accounts)
    {
        lines.push_back(accountToLine(*entry.second));
    }
    return writeLines(accountsPath, lines);
}

void FileManager::loadTransactions(std::vector<Transaction>& transactions) const
{
    std::ifstream file(transactionsPath);
    if (!file.is_open())
    {
        return;
    }

    std::string line;
    while (std::getline(file, line))
    {
        line = removeLineEnding(line);
        if (line.empty())
        {
            continue;
        }

        try
        {
            transactions.push_back(parseTransaction(line));
        }
        catch (const std::exception&)
        {
            std::cerr << "Warning: skipped an invalid record in " << transactionsPath << "\n";
        }
    }
}

bool FileManager::appendTransaction(const Transaction& transaction) const
{
    std::ofstream file(transactionsPath, std::ios::app);
    if (!file.is_open())
    {
        return false;
    }
    file << transactionToLine(transaction) << "\n";
    file.flush();
    return file.good();
}
