# Banking Simulation System

A console-based banking simulation written in C++17. Customers can open Savings or Current accounts, deposit, withdraw, transfer money, change their PIN and view transaction history. An administrator can view, search, block and unblock accounts and see bank statistics. All data is saved in text files.

## Requirements

- g++ 9 or newer (MinGW-w64 / MSYS2 / WinLibs on Windows). Check with `g++ --version`.
- Visual Studio Code (optional, any terminal works).

## Compile and Run (Windows, VS Code terminal)

Open the `BankingSimulation` folder in VS Code, open the terminal and run these from inside the folder:

```
g++ -std=c++17 -Wall -Wextra -o BankingSimulation.exe main.cpp Bank.cpp Account.cpp SavingsAccount.cpp CurrentAccount.cpp Transaction.cpp Authentication.cpp FileManager.cpp Input.cpp
.\BankingSimulation.exe
```

Always start the program from the project folder, because it reads and writes `data/accounts.txt` and `data/transactions.txt` relative to the current directory. On Linux or macOS use `./BankingSimulation.exe` or any output name.

## Login Details

- Admin username: `admin`
- Admin password: `admin123`
- User accounts are created from the main menu. The first account number is 100001.

## Account Rules

| Rule | Savings | Current |
| --- | --- | --- |
| Minimum balance | Rs. 500 | Rs. 1000 |
| Limit per withdrawal or transfer | Rs. 25,000 | Rs. 1,00,000 |
| Interest | 4% per year, credited monthly by the admin | None |

## Security

- PINs are 4 digits and stored only as a salted hash.
- Three wrong PIN entries lock the account. The lock is saved, so restarting does not clear it. The admin can unblock.
- Zero and negative amounts, overdrafts, transfers to unknown accounts and transfers to the same account are rejected.
- Admin login allows three attempts per visit.

## Project Structure

```
BankingSimulation/
    main.cpp               menus and screens
    Bank.h / Bank.cpp      bank logic
    Account.h / .cpp       abstract base class
    SavingsAccount.h / .cpp
    CurrentAccount.h / .cpp
    Transaction.h / .cpp   transaction record
    Authentication.h / .cpp  hashing, login, lockout
    FileManager.h / .cpp   data file reading and writing
    Input.h / Input.cpp    validated keyboard input
    data/accounts.txt
    data/transactions.txt
```

## Data File Format

Fields are separated by `|`, one record per line.

- accounts.txt: `accountNumber|type|name|pinHash|balance|status|failedAttempts`
- transactions.txt: `id|accountNumber|type|amount|balanceAfter|timestamp|relatedAccount`

To start fresh, delete the contents of both files (or the whole `data` folder). Do not edit the files while the program is running.

## Notes

- PIN entry is visible on screen. This is a simplification for the console.
- The "Apply Monthly Interest" admin option credits interest every time it is chosen, so use it once per simulated month.

## System Architecture & Workflow

![BankingSimulation Architecture](image/e9a639d4-4d50-43e0-98ac-c3866e4d1f75.webp)

### Execution Flow Animation
![BankingSimulation Workflow GIF](image/af3e7094-0656-4541-af41-be11325c3abf.gif)
