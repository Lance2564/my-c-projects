#ifndef ACCOUNT_H
#define ACCOUNT_H

typedef struct {
    int id;
    char *name;
    long long int balance;
} Account;

typedef struct {
    Account *accounts;
    int num_accounts;
    int capacity;
} AccountArray;

typedef enum { TRANSACTION_OK, TRANSACTION_NOT_FOUND, TRANSACTION_INSUFFICIENT_FUNDS, TRANSACTION_INVALID_AMOUNT } Transaction;
typedef enum { ACCOUNT_FULL_ERR, ACCOUNT_ADD_OK, NO_NAME_ERR } AccountStuff;
typedef enum { SAFE, NO_DECIMAL, INVALID_INPUT } FloatConversionStuff;
typedef enum { DEPOSIT = 1, WITHDRAW = 2, TRANSFER = 3, ADD_ACC = 4, PRINT = 5, EXIT = 6 } Choice;

typedef void (*AccountAction)(AccountArray *);
typedef struct {
    int input;
    AccountAction function;
} LookupTable;

// Transaction functions
Transaction deposit(Account *account, long long to_deposit);
Transaction withdraw(Account *account, long long to_withdraw);
Transaction transfer(Account *donor, Account *receiver, long long amount);

// Account functions
AccountStuff add_account(const char *name, AccountArray *array);
Account *find_account(AccountArray array, int id);
Account *increase_array_capacity(AccountArray *array, Account *accounts);

#endif