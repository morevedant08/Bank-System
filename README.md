# Bank-System
# Advanced Banking Management System

A menu-driven, console-based banking simulation written in **C**, featuring a dual-portal (Admin/User) architecture, file-based data persistence, password masking, and a gamified reward system.

Developed as a course project for **Problem Solving and Programming (PSP)** at Vishwakarma Institute of Technology, Pune (AI & Data Science), Academic Year 2025–2026.

## Table of Contents

- [Overview](#overview)
- [Authors](#authors)
- [Features](#features)
- [Tech Stack](#tech-stack)
- [System Architecture](#system-architecture)
- [Data Structures](#data-structures)
- [Core Modules](#core-modules)
- [Security Features](#security-features)
- [Getting Started](#getting-started)
- [Feature Comparison](#feature-comparison)
- [Limitations](#limitations)
- [Future Work](#future-work)
- [References](#references)

## Overview

The Advanced Banking Management System simulates essential banking operations — account creation, deposits, withdrawals, balance inquiry, and account deletion — through a terminal-based application. It separates administrative and user-level access via a dual-portal design, persists data using flat-file storage, and rewards users with random vouchers for consistent engagement.

## Authors

- Vedant More `[1251010533]`
- Mandar Motghare `[1251010674]`
- Abhishek Mule `[1251010555]`
- Munawwar Sayyed `[1251010607]`

**Guided by:** Prof. Neha Rajas

## Features

- ✅ Account creation with age (≥18) and minimum initial deposit (₹500) validation
- ✅ Auto-incremented account numbers (starting from 1001)
- ✅ Deposit, withdrawal, and balance inquiry operations
- ✅ Account deletion with credential confirmation
- ✅ Password masking via `getch()` (characters echoed as `*`)
- ✅ Transaction logging with timestamps
- ✅ Reward voucher system — random reward granted every 3rd successful deposit
- ✅ Separate Admin Portal (view all accounts/transactions) and User Portal
- ✅ Flat-file persistence (`account.txt`, `transaction.txt`) using pipe-delimited records

## Tech Stack

| Component | Details |
|---|---|
| Language | C |
| Compiler | GCC (MinGW) |
| Platform Tested | Windows 10 |
| Libraries | `conio.h` (for `getch()`), standard C I/O |
| Storage | Flat text files (pipe-delimited) |

## System Architecture

The application follows a **dual-portal architecture**:

- `main()` presents three options: **Admin Portal**, **User Portal**, and **Exit**
- **Admin Portal** — requires credential verification; provides system-level views of all accounts and transactions
- **User Portal** — provides direct access to individual banking operations

Data is stored persistently in two plain-text files:
- `account.txt` — account records (account number, name, age, DOB, password, balance, deposit count, creation timestamp)
- `transaction.txt` — transaction log

## Data Structures

```c
struct Account {
    int acc_no;
    char name[50];
    int age;
    char dob[15];
    char password[20];
    float balance;
    int deposit_count;
    char created_on[30];
};

struct Transaction {
    int acc_no;
    char action[20];
    float amount;
    float balance_after;
    char trans_time[30];
};
```

## Core Modules

| Function | Description |
|---|---|
| `CreateAccount()` | Validates age (≥18) and initial deposit willingness, auto-generates account number, captures masked password, writes record to file |
| `DepositeMoney()` | Validates credentials, updates balance, increments deposit count, triggers reward on every 3rd deposit, logs transaction |
| `WithdrawMoney()` | Validates credentials and sufficient balance, deducts amount, logs transaction |
| `CheckBalance()` | Displays current balance after credential verification |
| `DeleteAccount()` | Removes account record by rewriting all other records to a temp file, then replacing the original |
| `LogTransaction()` | Appends a timestamped record to `transaction.txt` for all financial operations |
| `AdminLogin()` / `AdminPortal()` | Verifies hardcoded admin credentials; provides views of all accounts and transactions |
| `GiveReward()` | Uses `srand(time(NULL))` to randomly select a reward voucher from a predefined array |

## Security Features

- **Password masking** — `getPassword()` reads characters one-by-one via `getch()`, printing `*` for each
- **Credential validation** — all sensitive operations require matching account number and password
- **Minimum balance enforcement** — account creation blocked unless initial deposit ≥ ₹500
- **Age restriction** — accounts cannot be created for users under 18

## Getting Started

### Prerequisites
- GCC compiler (e.g., via MinGW on Windows)

### Build & Run

```bash
gcc banking_system.c -o banking_system
./banking_system
```

> Note: This project uses `conio.h`, so it is intended to run on Windows or an environment with an equivalent library available.

## Feature Comparison

| Feature | Traditional System | This System |
|---|---|---|
| Authentication | Basic PIN | Password-masked `getch()` |
| Account Generation | Manual | Auto-incremented ID |
| Storage | Database / Paper | Flat file (`account.txt`) |
| Transactions | Ledger | Logged to `transaction.txt` |
| Rewards | None | Random voucher every 3rd deposit |
| Admin Access | Separate software | Integrated portal |
| Password Visibility | Visible | Masked with `*` |

## Limitations

- Passwords are stored in **plaintext** within `account.txt`; hashing was not implemented
- Concurrent file access is not supported; simultaneous operations may corrupt records
- Use of `getch()` (`conio.h`) restricts portability to Windows platforms
- `float` is used for balance; production systems should use fixed-point arithmetic or `long double` to avoid precision errors
- Admin credentials are hardcoded as macros — not suitable for production

## Future Work

- Implement SHA-256 password hashing
- Migrate storage backend to SQLite for concurrent access
- Add interest calculation features
- Introduce inter-account fund transfers
- Port to a cross-platform terminal interface using `ncurses` for Linux/macOS compatibility

## References

1. B. W. Kernighan and D. M. Ritchie, *The C Programming Language*, 2nd ed. Englewood Cliffs, NJ: Prentice Hall, 1988.
2. D. E. Knuth, *The Art of Computer Programming, Vol. 1: Fundamental Algorithms*, 3rd ed. Reading, MA: Addison-Wesley, 1998.
3. A. Silberschatz, P. B. Galvin, and G. Gagne, *Operating System Concepts*, 10th ed. Hoboken, NJ: Wiley, 2018.
4. J. Hamari, J. Koivisto, and H. Sarsa, "Does gamification work? — A literature review of empirical studies on gamification," in Proc. 47th Hawaii Int. Conf. Syst. Sci. (HICSS), Waikoloa, HI, 2014, pp. 3025–3034.
5. Y. Shafranovich, "Common Format and MIME Type for Comma-Separated Values (CSV) Files," IETF RFC 4180, Oct. 2005.
6. S. Prata, *C Primer Plus*, 6th ed. Upper Saddle River, NJ: Addison-Wesley, 2013.
7. R. Sedgewick and K. Wayne, *Algorithms*, 4th ed. Upper Saddle River, NJ: Addison-Wesley, 2011.

## License

Academic project developed for educational purposes as part of the PSP course curriculum. Not intended for production use.
