#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

#include "Authentication.h"
#include "Bank.h"
#include "CurrentAccount.h"
#include "Input.h"
#include "SavingsAccount.h"
#include "Transaction.h"

namespace
{
    void printHeader(const std::string &title)
    {
        const int width = 40;
        int padding = (width - static_cast<int>(title.size())) / 2;
        if (padding < 0)
        {
            padding = 0;
        }

        std::cout << std::string(width, '=') << "\n";
        std::cout << std::string(padding, ' ') << title << "\n";
        std::cout << std::string(width, '=') << "\n\n";
    }

    void createAccountScreen(Bank &bank)
    {
        Input::clearScreen();
        printHeader("CREATE NEW ACCOUNT");

        std::string name = Input::readName("Full name: ");

        std::cout << "\n1. Savings Account (minimum balance " << formatMoney(SavingsAccount::MINIMUM_BALANCE)
                  << ", interest " << formatAmount(SavingsAccount::INTEREST_RATE * 100) << "% per year)\n";
        std::cout << "2. Current Account (minimum balance " << formatMoney(CurrentAccount::MINIMUM_BALANCE)
                  << ")\n\n";
        int typeChoice = Input::readMenuChoice("Choose account type: ", 1, 2);
        AccountType type = (typeChoice == 1) ? AccountType::Savings : AccountType::Current;

        std::cout << "\nChoose a 4 digit PIN.\n";
        std::string pin = Input::readPin("Set PIN: ");
        std::string confirmPin = Input::readPin("Confirm PIN: ");
        if (pin != confirmPin)
        {
            std::cout << "\nThe PINs do not match. The account was not created.\n";
            Input::pause();
            return;
        }

        double openingDeposit = Input::readAmount("Opening deposit: Rs. ");

        try
        {
            int number = bank.createAccount(name, type, pin, openingDeposit);
            std::cout << "\nAccount created successfully.\n";
            std::cout << "Your account number is " << number << ". Please remember it for login.\n";
        }
        catch (const BankException &error)
        {
            std::cout << "\nAccount could not be created: " << error.what() << "\n";
        }
        Input::pause();
    }

    void depositScreen(Bank &bank, Account &account)
    {
        double amount = Input::readAmount("Deposit amount: Rs. ");
        try
        {
            bank.deposit(account, amount);
            std::cout << "\nDeposit successful. New balance: " << formatMoney(account.getBalance()) << "\n";
        }
        catch (const BankException &error)
        {
            std::cout << "\nDeposit failed: " << error.what() << "\n";
        }
    }

    void withdrawScreen(Bank &bank, Account &account)
    {
        double amount = Input::readAmount("Withdrawal amount: Rs. ");
        try
        {
            bank.withdraw(account, amount);
            std::cout << "\nWithdrawal successful. New balance: " << formatMoney(account.getBalance()) << "\n";
        }
        catch (const BankException &error)
        {
            std::cout << "\nWithdrawal failed: " << error.what() << "\n";
        }
    }

    void transferScreen(Bank &bank, Account &account)
    {
        int receiverNumber = Input::readAccountNumber("Receiver account number: ");
        double amount = Input::readAmount("Transfer amount: Rs. ");
        try
        {
            bank.transfer(account, receiverNumber, amount);
            std::cout << "\nTransfer successful. New balance: " << formatMoney(account.getBalance()) << "\n";
        }
        catch (const BankException &error)
        {
            std::cout << "\nTransfer failed: " << error.what() << "\n";
        }
    }

    void historyScreen(const Bank &bank, const Account &account)
    {
        std::vector<Transaction> history = bank.getTransactions(account.getAccountNumber());
        if (history.empty())
        {
            std::cout << "No transactions found for this account.\n";
            return;
        }

        std::reverse(history.begin(), history.end());
        Transaction::printHeader();
        for (const Transaction &transaction : history)
        {
            transaction.print();
        }
        std::cout << "\nTotal transactions: " << history.size() << " (latest first)\n";
    }

    void changePinScreen(Bank &bank, Account &account)
    {
        std::string oldPin = Input::readPin("Current PIN: ");
        std::string newPin = Input::readPin("New PIN: ");
        std::string confirmPin = Input::readPin("Confirm new PIN: ");

        if (newPin != confirmPin)
        {
            std::cout << "\nThe new PINs do not match. Your PIN was not changed.\n";
            return;
        }

        try
        {
            bank.changePin(account, oldPin, newPin);
            std::cout << "\nYour PIN has been changed successfully.\n";
        }
        catch (const BankException &error)
        {
            std::cout << "\nPIN change failed: " << error.what() << "\n";
        }
    }

    void userSession(Bank &bank, Account &account)
    {
        bool loggedIn = true;
        while (loggedIn)
        {
            Input::clearScreen();
            printHeader("ACCOUNT DASHBOARD");
            std::cout << "Logged in as " << account.getHolderName() << " (" << account.getAccountNumber()
                      << ")\n\n";
            std::cout << "1. Check Balance\n";
            std::cout << "2. Deposit Money\n";
            std::cout << "3. Withdraw Money\n";
            std::cout << "4. Transfer Money\n";
            std::cout << "5. Transaction History\n";
            std::cout << "6. Account Details\n";
            std::cout << "7. Change PIN\n";
            std::cout << "8. Logout\n\n";

            int choice = Input::readMenuChoice("Enter your choice: ", 1, 8);
            std::cout << "\n";

            switch (choice)
            {
            case 1:
                std::cout << "Current balance: " << formatMoney(account.getBalance()) << "\n";
                break;
            case 2:
                depositScreen(bank, account);
                break;
            case 3:
                withdrawScreen(bank, account);
                break;
            case 4:
                transferScreen(bank, account);
                break;
            case 5:
                historyScreen(bank, account);
                break;
            case 6:
                account.displayDetails();
                break;
            case 7:
                changePinScreen(bank, account);
                break;
            case 8:
                loggedIn = false;
                std::cout << "You have been logged out safely.\n";
                break;
            }
            Input::pause();
        }
    }

    void loginScreen(Bank &bank, Authentication &authentication)
    {
        Input::clearScreen();
        printHeader("USER LOGIN");

        int number = Input::readAccountNumber("Account number: ");
        std::string pin = Input::readPin("PIN: ");

        Account *account = nullptr;
        try
        {
            account = &authentication.loginUser(number, pin);
            std::cout << "\nLogin successful. Welcome, " << account->getHolderName() << ".\n";
        }
        catch (const BankException &error)
        {
            std::cout << "\n"
                      << error.what() << "\n";
        }
        Input::pause();

        if (account != nullptr)
        {
            userSession(bank, *account);
        }
    }

    void viewAllAccountsScreen(const Bank &bank)
    {
        if (bank.getTotalAccounts() == 0)
        {
            std::cout << "No accounts have been registered yet.\n";
            return;
        }

        std::cout << "Sort accounts by:\n";
        std::cout << "1. Account number\n";
        std::cout << "2. Balance (highest first)\n";
        std::cout << "3. Holder name\n\n";
        int choice = Input::readMenuChoice("Enter your choice: ", 1, 3);

        SortOrder order = SortOrder::ByAccountNumber;
        if (choice == 2)
        {
            order = SortOrder::ByBalanceDescending;
        }
        else if (choice == 3)
        {
            order = SortOrder::ByName;
        }

        std::vector<const Account *> list = bank.getSortedAccounts(order);
        std::cout << "\n";
        Account::printRowHeader();
        for (const Account *account : list)
        {
            account->displayRow();
        }
        std::cout << "\nTotal accounts: " << list.size() << "\n";
    }

    void searchAccountScreen(const Bank &bank)
    {
        int number = Input::readAccountNumber("Account number to search: ");
        const Account *account = bank.findAccount(number);
        if (account == nullptr)
        {
            std::cout << "\nNo account was found with number " << number << ".\n";
            return;
        }

        std::cout << "\n";
        account->displayDetails();
        std::cout << std::left << std::setw(20) << "Failed PIN Attempts" << ": " << account->getFailedAttempts()
                  << " of " << Authentication::MAX_ATTEMPTS << "\n";
        std::cout << std::left << std::setw(20) << "Transactions" << ": "
                  << bank.getTransactions(number).size() << "\n";
    }

    void statisticsScreen(const Bank &bank)
    {
        int total = bank.getTotalAccounts();
        double totalBalance = bank.getTotalBalance();
        double average = (total > 0) ? totalBalance / total : 0.0;

        std::cout << std::left;
        std::cout << std::setw(24) << "Total accounts" << ": " << total << "\n";
        std::cout << std::setw(24) << "Savings accounts" << ": " << bank.countByType(AccountType::Savings) << "\n";
        std::cout << std::setw(24) << "Current accounts" << ": " << bank.countByType(AccountType::Current) << "\n";
        std::cout << std::setw(24) << "Active accounts" << ": " << bank.countByStatus(AccountStatus::Active)
                  << "\n";
        std::cout << std::setw(24) << "Blocked accounts" << ": " << bank.countByStatus(AccountStatus::Blocked)
                  << "\n";
        std::cout << std::setw(24) << "Locked accounts" << ": " << bank.countByStatus(AccountStatus::Locked)
                  << "\n";
        std::cout << std::setw(24) << "Total bank balance" << ": " << formatMoney(totalBalance) << "\n";
        std::cout << std::setw(24) << "Average balance" << ": " << formatMoney(average) << "\n";

        const Account *richest = bank.getRichestAccount();
        if (richest != nullptr)
        {
            std::cout << std::setw(24) << "Highest balance" << ": " << formatMoney(richest->getBalance())
                      << " (" << richest->getHolderName() << ", " << richest->getAccountNumber() << ")\n";
        }
        std::cout << std::setw(24) << "Total transactions" << ": " << bank.getTransactions().size() << "\n";
    }

    void blockAccountScreen(Bank &bank)
    {
        int number = Input::readAccountNumber("Account number to block: ");
        try
        {
            bank.blockAccount(number);
            std::cout << "\nAccount " << number << " has been blocked.\n";
        }
        catch (const BankException &error)
        {
            std::cout << "\n"
                      << error.what() << "\n";
        }
    }

    void unblockAccountScreen(Bank &bank)
    {
        int number = Input::readAccountNumber("Account number to unblock: ");
        try
        {
            bank.unblockAccount(number);
            std::cout << "\nAccount " << number << " is active again.\n";
        }
        catch (const BankException &error)
        {
            std::cout << "\n"
                      << error.what() << "\n";
        }
    }

    void transactionOverviewScreen(const Bank &bank)
    {
        const std::vector<Transaction> &all = bank.getTransactions();
        if (all.empty())
        {
            std::cout << "No transactions have been recorded yet.\n";
            return;
        }

        std::unordered_map<std::string, int> counts = bank.countTransactionsByType();
        std::cout << "Total transactions: " << all.size() << "\n\n";
        for (TransactionType type : Transaction::allTypes())
        {
            std::string name = Transaction::typeName(type);
            auto found = counts.find(name);
            int count = (found == counts.end()) ? 0 : found->second;
            std::cout << std::left << std::setw(20) << name << ": " << count << "\n";
        }

        std::cout << "\nMost recent transactions:\n\n";
        Transaction::printHeader();
        std::size_t shown = std::min<std::size_t>(5, all.size());
        for (std::size_t i = 0; i < shown; ++i)
        {
            all[all.size() - 1 - i].print();
        }
    }

    void interestScreen(Bank &bank)
    {
        std::cout << "Monthly interest will be credited to every active savings account.\n";
        std::cout << "Enter 1 to continue or 2 to cancel.\n\n";
        int choice = Input::readMenuChoice("Enter your choice: ", 1, 2);
        if (choice == 2)
        {
            std::cout << "\nInterest was not applied.\n";
            return;
        }

        try
        {
            int credited = bank.applyMonthlyInterest();
            std::cout << "\nInterest credited to " << credited << " account(s).\n";
        }
        catch (const BankException &error)
        {
            std::cout << "\n"
                      << error.what() << "\n";
        }
    }

    void adminSession(Bank &bank)
    {
        bool loggedIn = true;
        while (loggedIn)
        {
            Input::clearScreen();
            printHeader("ADMIN DASHBOARD");
            std::cout << "1. View All Accounts\n";
            std::cout << "2. Search Account\n";
            std::cout << "3. Bank Statistics\n";
            std::cout << "4. Block Account\n";
            std::cout << "5. Unblock Account\n";
            std::cout << "6. Transaction Overview\n";
            std::cout << "7. Apply Monthly Interest\n";
            std::cout << "8. Logout\n\n";

            int choice = Input::readMenuChoice("Enter your choice: ", 1, 8);
            std::cout << "\n";

            switch (choice)
            {
            case 1:
                viewAllAccountsScreen(bank);
                break;
            case 2:
                searchAccountScreen(bank);
                break;
            case 3:
                statisticsScreen(bank);
                break;
            case 4:
                blockAccountScreen(bank);
                break;
            case 5:
                unblockAccountScreen(bank);
                break;
            case 6:
                transactionOverviewScreen(bank);
                break;
            case 7:
                interestScreen(bank);
                break;
            case 8:
                loggedIn = false;
                std::cout << "Admin logged out.\n";
                break;
            }
            Input::pause();
        }
    }

    void adminLoginScreen(Bank &bank, const Authentication &authentication)
    {
        Input::clearScreen();
        printHeader("ADMIN LOGIN");

        for (int attempt = 1; attempt <= Authentication::MAX_ATTEMPTS; ++attempt)
        {
            std::string username = Input::readLine("Username: ");
            std::string password = Input::readLine("Password: ");

            if (authentication.verifyAdmin(username, password))
            {
                std::cout << "\nAdmin login successful.\n";
                Input::pause();
                adminSession(bank);
                return;
            }

            int remaining = Authentication::MAX_ATTEMPTS - attempt;
            if (remaining > 0)
            {
                std::cout << "\nInvalid admin credentials. " << remaining << " attempt(s) remaining.\n\n";
            }
        }

        std::cout << "\nToo many incorrect attempts. Returning to the main menu.\n";
        Input::pause();
    }
}

int main()
{
    Bank bank;
    Authentication authentication(bank);

    bool running = true;
    while (running)
    {
        Input::clearScreen();
        printHeader("BANKING SIMULATION SYSTEM");
        std::cout << "1. Create Account\n";
        std::cout << "2. Login\n";
        std::cout << "3. Admin Login\n";
        std::cout << "4. Exit\n\n";

        int choice = Input::readMenuChoice("Enter your choice: ", 1, 4);

        try
        {
            switch (choice)
            {
            case 1:
                createAccountScreen(bank);
                break;
            case 2:
                loginScreen(bank, authentication);
                break;
            case 3:
                adminLoginScreen(bank, authentication);
                break;
            case 4:
                running = false;
                break;
            }
        }
        catch (const std::exception &error)
        {
            std::cout << "\nUnexpected error: " << error.what() << "\n";
            Input::pause();
        }
    }

    std::cout << "\nThank you for using the Banking Simulation System.\n";
    return 0;
}
