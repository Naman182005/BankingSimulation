#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Account.h"
#include "Transaction.h"

using AccountMap = std::map<int, std::unique_ptr<Account>>;

class FileManager
{
private:
    std::string accountsPath;
    std::string transactionsPath;

    bool writeLines(const std::string& path, const std::vector<std::string>& lines) const;

public:
    explicit FileManager(const std::string& directory);

    void loadAccounts(AccountMap& accounts) const;
    bool saveAccounts(const AccountMap& accounts) const;

    void loadTransactions(std::vector<Transaction>& transactions) const;
    bool appendTransaction(const Transaction& transaction) const;
};

#endif
