/*
 * Bank Account & Transaction Ledger
 * Language: C
 *
 * Features:
 * - Open bank accounts
 * - Deposit and withdraw money
 * - Transfer funds between accounts
 * - Enforce a minimum balance
 * - List accounts below a chosen balance threshold
 *
 * Compile: gcc -std=c11 -Wall -Wextra -Wpedantic -o bank_ledger main.c
 * Run:     ./bank_ledger
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define NAME_LENGTH 100
#define TYPE_LENGTH 20
#define MINIMUM_BALANCE 500.0

typedef struct {
    int year;
    int month;
    int day;
} Date;

typedef struct {
    int account_number;
    char holder_name[NAME_LENGTH];
    char account_type[TYPE_LENGTH];
    double balance;
    struct {
        int year;
        int month;
        int day;
    } last_transaction_date; /* Nested date structure inside Account. */
} Account;

static Account accounts[MAX_ACCOUNTS];
static int account_count = 0;

static void get_today(int *year, int *month, int *day)
{
    time_t now = time(NULL);
    struct tm *local = localtime(&now);

    if (local == NULL) {
        *year = 1970;
        *month = 1;
        *day = 1;
        return;
    }

    *year = local->tm_year + 1900;
    *month = local->tm_mon + 1;
    *day = local->tm_mday;
}

static void update_transaction_date(Account *account)
{
    get_today(&account->last_transaction_date.year,
              &account->last_transaction_date.month,
              &account->last_transaction_date.day);
}

static void clear_input_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard remaining input. */
    }
}

static int read_int(const char *prompt, int *value)
{
    printf("%s", prompt);
    if (scanf("%d", value) != 1) {
        clear_input_line();
        printf("Invalid input. Please enter a whole number.\n");
        return 0;
    }
    clear_input_line();
    return 1;
}

static int read_double(const char *prompt, double *value)
{
    printf("%s", prompt);
    if (scanf("%lf", value) != 1) {
        clear_input_line();
        printf("Invalid input. Please enter a number.\n");
        return 0;
    }
    clear_input_line();

    if (*value < 0.0) {
        printf("Amount cannot be negative.\n");
        return 0;
    }
    return 1;
}

static int find_account_index(int account_number)
{
    int i;
    for (i = 0; i < account_count; ++i) {
        if (accounts[i].account_number == account_number) {
            return i;
        }
    }
    return -1;
}

static void print_account(const Account *account)
{
    printf("Account number : %d\n", account->account_number);
    printf("Holder name    : %s\n", account->holder_name);
    printf("Account type   : %s\n", account->account_type);
    printf("Balance        : %.2f\n", account->balance);
    printf("Last transaction date: %04d-%02d-%02d\n",
           account->last_transaction_date.year,
           account->last_transaction_date.month,
           account->last_transaction_date.day);
    printf("----------------------------------------\n");
}

static void open_account(void)
{
    Account new_account;
    int account_number;
    int type_choice;
    double opening_balance;

    if (account_count >= MAX_ACCOUNTS) {
        printf("Account storage is full. Cannot open more accounts.\n");
        return;
    }

    if (!read_int("Enter a unique account number: ", &account_number)) {
        return;
    }

    if (account_number <= 0) {
        printf("Account number must be positive.\n");
        return;
    }
    if (find_account_index(account_number) != -1) {
        printf("That account number already exists.\n");
        return;
    }

    printf("Enter account holder name: ");
    if (fgets(new_account.holder_name, sizeof new_account.holder_name, stdin) == NULL) {
        printf("Could not read holder name.\n");
        return;
    }
    new_account.holder_name[strcspn(new_account.holder_name, "\n")] = '\0';
    if (new_account.holder_name[0] == '\0') {
        printf("Holder name cannot be empty.\n");
        return;
    }

    printf("Choose account type:\n1. Savings\n2. Current\n");
    if (!read_int("Enter choice: ", &type_choice)) {
        return;
    }
    if (type_choice == 1) {
        (void)snprintf(new_account.account_type, sizeof new_account.account_type, "Savings");
    } else if (type_choice == 2) {
        (void)snprintf(new_account.account_type, sizeof new_account.account_type, "Current");
    } else {
        printf("Invalid account type choice.\n");
        return;
    }

    if (!read_double("Enter opening balance (minimum 500.00): ", &opening_balance)) {
        return;
    }
    if (opening_balance < MINIMUM_BALANCE) {
        printf("Opening balance must be at least %.2f.\n", MINIMUM_BALANCE);
        return;
    }

    new_account.account_number = account_number;
    new_account.balance = opening_balance;
    update_transaction_date(&new_account);
    accounts[account_count++] = new_account;

    printf("Account opened successfully.\n");
}

static void deposit_money(void)
{
    int account_number;
    double amount;
    int index;

    if (!read_int("Enter account number: ", &account_number)) {
        return;
    }
    index = find_account_index(account_number);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }
    if (!read_double("Enter deposit amount: ", &amount)) {
        return;
    }
    if (amount <= 0.0) {
        printf("Deposit amount must be greater than zero.\n");
        return;
    }

    accounts[index].balance += amount;
    update_transaction_date(&accounts[index]);
    printf("Deposit successful. New balance: %.2f\n", accounts[index].balance);
}

static void withdraw_money(void)
{
    int account_number;
    double amount;
    int index;

    if (!read_int("Enter account number: ", &account_number)) {
        return;
    }
    index = find_account_index(account_number);
    if (index == -1) {
        printf("Account not found.\n");
        return;
    }
    if (!read_double("Enter withdrawal amount: ", &amount)) {
        return;
    }
    if (amount <= 0.0) {
        printf("Withdrawal amount must be greater than zero.\n");
        return;
    }
    if (accounts[index].balance - amount < MINIMUM_BALANCE) {
        printf("Withdrawal denied. Balance must remain at least %.2f.\n",
               MINIMUM_BALANCE);
        return;
    }

    accounts[index].balance -= amount;
    update_transaction_date(&accounts[index]);
    printf("Withdrawal successful. New balance: %.2f\n", accounts[index].balance);
}

static void transfer_money(void)
{
    int source_number;
    int destination_number;
    int source_index;
    int destination_index;
    double amount;

    if (!read_int("Enter source account number: ", &source_number)) {
        return;
    }
    if (!read_int("Enter destination account number: ", &destination_number)) {
        return;
    }
    if (source_number == destination_number) {
        printf("Source and destination accounts must be different.\n");
        return;
    }

    source_index = find_account_index(source_number);
    destination_index = find_account_index(destination_number);
    if (source_index == -1 || destination_index == -1) {
        printf("Source or destination account was not found.\n");
        return;
    }
    if (!read_double("Enter transfer amount: ", &amount)) {
        return;
    }
    if (amount <= 0.0) {
        printf("Transfer amount must be greater than zero.\n");
        return;
    }
    if (accounts[source_index].balance - amount < MINIMUM_BALANCE) {
        printf("Transfer denied. Source account must retain at least %.2f.\n",
               MINIMUM_BALANCE);
        return;
    }

    accounts[source_index].balance -= amount;
    accounts[destination_index].balance += amount;
    update_transaction_date(&accounts[source_index]);
    update_transaction_date(&accounts[destination_index]);

    printf("Transfer successful.\n");
    printf("Source balance: %.2f\n", accounts[source_index].balance);
    printf("Destination balance: %.2f\n", accounts[destination_index].balance);
}

static void list_accounts(void)
{
    int i;

    if (account_count == 0) {
        printf("No accounts have been opened yet.\n");
        return;
    }

    printf("\nAll accounts (%d):\n", account_count);
    printf("========================================\n");
    for (i = 0; i < account_count; ++i) {
        print_account(&accounts[i]);
    }
}

static void list_accounts_below_threshold(void)
{
    double threshold;
    int i;
    int found = 0;

    if (!read_double("List accounts with balance below: ", &threshold)) {
        return;
    }

    printf("\nAccounts with balance below %.2f:\n", threshold);
    printf("========================================\n");
    for (i = 0; i < account_count; ++i) {
        if (accounts[i].balance < threshold) {
            print_account(&accounts[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("No accounts found below that threshold.\n");
    }
}

static void show_menu(void)
{
    printf("\n=== Bank Account & Transaction Ledger ===\n");
    printf("1. Open account\n");
    printf("2. Deposit money\n");
    printf("3. Withdraw money\n");
    printf("4. Transfer funds\n");
    printf("5. List all accounts\n");
    printf("6. List accounts below a balance threshold\n");
    printf("0. Exit\n");
}

int main(void)
{
    int choice;

    for (;;) {
        show_menu();
        if (!read_int("Enter your choice: ", &choice)) {
            continue;
        }

        switch (choice) {
            case 1:
                open_account();
                break;
            case 2:
                deposit_money();
                break;
            case 3:
                withdraw_money();
                break;
            case 4:
                transfer_money();
                break;
            case 5:
                list_accounts();
                break;
            case 6:
                list_accounts_below_threshold();
                break;
            case 0:
                printf("Thank you for using the Bank Account & Transaction Ledger.\n");
                return EXIT_SUCCESS;
            default:
                printf("Invalid choice. Please select a listed option.\n");
                break;
        }
    }
}
