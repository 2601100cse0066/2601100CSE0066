# Bank Account & Transaction Ledger

A menu-driven **C language** project for managing bank accounts and basic transactions.

## Features

- Open a savings or current account
- Store account number, holder name, account type, balance, and last transaction date
- Deposit money
- Withdraw money while enforcing a minimum balance
- Transfer money between two different accounts
- List all accounts
- List accounts whose balance is below a user-provided threshold
- Validate common input errors and prevent duplicate account numbers

## Requirements

- A C compiler such as GCC or Clang
- A terminal or command prompt

## Compile and run

### Linux / macOS

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -o bank_ledger main.c
./bank_ledger
```

### Windows (MinGW GCC)

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -o bank_ledger.exe main.c
bank_ledger.exe
```

## Minimum balance rule

The program uses a minimum balance of **500.00** for every account. An account cannot be opened with a smaller opening balance, and a withdrawal or transfer is rejected if it would leave the source account with less than 500.00. You can change this value by editing `MINIMUM_BALANCE` near the top of `main.c`.

## Data structure

The `Account` structure stores:

- `account_number`
- `holder_name`
- `account_type`
- `balance`
- `last_transaction_date` — a nested date structure containing year, month, and day

## Important note

This is an educational, in-memory demonstration. Account information is held in an array and is **not saved to a file or database**, so the data is cleared when the program exits. It is not intended for real banking or production use.
