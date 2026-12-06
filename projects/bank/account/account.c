#include "account.h"
#include "../input/io_and_validation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Transaction deposit(Account *account, long long to_deposit) {
    // Checks if the number is positive, if it is, deposits the money and returns TRANSACTION_OK
    if (is_positive(to_deposit)) {
        account->balance += to_deposit;
        return TRANSACTION_OK;
    }
    else
        return TRANSACTION_INVALID_AMOUNT; // else TRANSACTION_INVALID_AMOUNT since negative deposits shouldn't be allowed
}

Transaction withdraw(Account *account, long long to_withdraw) {
    // Checks if the number is positive, and there is enough balance, if yes, withdraws and returns TRANSACTION_OK
    if (is_positive(to_withdraw) && account->balance >= to_withdraw) {
        account->balance -= to_withdraw;
        return TRANSACTION_OK;
    }
    // if withdraw amount is negative, returns TRANSACTION_INVALID_AMOUNT
    else if (!(is_positive(to_withdraw)))
        return TRANSACTION_INVALID_AMOUNT;
    // else, the only possibility is not enough money.
    else
        return TRANSACTION_INSUFFICIENT_FUNDS;
}

Transaction transfer(Account *donor, Account *receiver, long long amount) {
    // Checks if amount is positive and donor has enough money
    if (is_positive(amount) && donor->balance >= amount) {
        donor->balance -= amount;    // cuts balance from donor
        receiver->balance += amount; // adds balance to receiver
        return TRANSACTION_OK;
    }
    else if (!(is_positive(amount)))
        return TRANSACTION_INVALID_AMOUNT; // negative amount is invalid
    else
        return TRANSACTION_INSUFFICIENT_FUNDS; // donor doesn't have enough money.
}

AccountStuff add_account(const char *name, AccountArray *array) {
    // Initialises the account
    Account account;
    account.id = (array->num_accounts != 0) ? (array->accounts[array->num_accounts - 1].id + 1) : 1; // Sets id one higher than the previous one
    account.balance = 0;                                                                             // Sets balance to 0

    if (name == NULL)
        return NO_NAME_ERR;

    account.name = malloc(strlen(name) + 1);
    sprintf(account.name, "%s", name);

    if (array->num_accounts == array->capacity)
        return ACCOUNT_FULL_ERR;

    array->accounts[array->num_accounts++] = account;
    return ACCOUNT_ADD_OK;
}

Account *find_account(AccountArray array, int id) {
    // for loop to find an account with matching id
    for (int i = 0; i < array.num_accounts; i++) {
        if (array.accounts[i].id == id)
            return &(array.accounts[i]);
    }

    // if none found, returns NULL
    return NULL;
}

Account *increase_array_capacity(AccountArray *array, Account *accounts) {
    // Doubles the array capacity
    unsigned long new_capacity = array->capacity * 2;
    Account *temp = realloc(accounts, new_capacity * sizeof(Account));

    // If for some reason memory allocation fails, program exits with error code 1
    if (temp == NULL) {
        puts("Something went terribly wrong!");
        puts("Our IT team will probably not look into this.");
        free(array);
        exit(1);
    }

    // Changes max size to new capacity here, so as not to have to do it in main
    array->capacity = new_capacity;

    // Returns the array
    return temp;
}