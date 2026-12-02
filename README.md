# Bank System (C++) — Part 1 & Part 2

A console banking application in C++ built in stages. Clients and their balances are saved in a text file, so the data stays after the program closes.

This repository has the first two versions, written with **functions, structs, enums and file handling**. The final version, rebuilt with **Object-Oriented Programming** (classes, inheritance) and extra features such as currency exchange, transfers and login history, is here: **[Bank-System-OOP-CPP](https://github.com/tsabbah/Bank-System-OOP-CPP)**.

## Project stages

| | Part 1 | Part 2 | Final version (OOP) |
|---|:---:|:---:|:---:|
| Client list, add, delete, update, find | ✅ | ✅ | ✅ |
| Deposit, withdraw, total balances | ✅ | ✅ | ✅ |
| Login screen | | ✅ | ✅ |
| Manage users (list, add, delete, update, find) | | ✅ | ✅ |
| User permissions (full access or per screen) | | ✅ | ✅ |
| Transfers, login history, currency exchange | | | ✅ |
| Written with classes (OOP) | | | ✅ |

## Part 1 — Clients and transactions

Folder: [`Part1`](Part1)

- Main menu with client management: show the client list, add, delete, update and find a client
- Transactions menu: deposit, withdraw (cannot withdraw more than the balance) and a total balances report
- Every change is saved to `BankFile.txt`
- Prevents duplicate account numbers

## Part 2 — Login, users and permissions

Folder: [`Part2`](Part2)

Everything in Part 1, plus:

- **Login screen:** the user must enter a valid username and password
- **Manage users:** list, add, delete, update and find users (saved in `Users.txt`)
- **Permissions:** a user can get full access, or access to selected screens only; screens without permission show "Access Denied"
- Safer input handling: invalid menu input no longer breaks the program

## How to run

1. Open the `Part1` or `Part2` folder.
2. Compile `main.cpp` with Visual Studio (create an empty C++ Console project and add the file), or from the command line:

   ```
   g++ main.cpp -o Bank.exe
   Bank.exe
   ```

3. Keep `BankFile.txt` (and `Users.txt` for Part 2) next to the program. They contain sample clients.
4. **Part 2 login:** username `Admin`, password `1234`.

> The sample clients are fictional. The program uses `system("cls")`, so it is made for the Windows console.

## Data file format

Each line is one record, with fields separated by `#//#`:

```
AccountNumber#//#Name#//#Phone#//#PinCode#//#Balance
A100#//#Ahmad Khalil#//#0590000001#//#1234#//#5000.000000
```
