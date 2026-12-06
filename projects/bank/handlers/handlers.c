#include "handlers.h"
#include "../input/io_and_validation.h"
#include <stdio.h>
#include <string.h>

void handle_deposit(AccountArray *accounts_arr) {
    // Gets dollars, converts it to cents, and then gets the id
    int dollars = get_dollars("Please enter how much you want to deposit: ");
    long long to_deposit = dollars_to_cents(dollars);
    int id = get_int("Please enter your id: ");

    Account *user_acc = find_account(*accounts_arr, id);

    // If account is valid(exists)
    if (validate_find_account(user_acc)) {
        int deposit_status = deposit(user_acc, to_deposit);

        // Checks if the transaction was successful or not
        switch (deposit_status) {
            case TRANSACTION_OK:
                puts("Successfully deposited!");
                break;
            case TRANSACTION_INVALID_AMOUNT:
                puts("Please enter a valid amount!");
                break;
        }
    }
    // Informs the user if account doesn't exist
    else
        puts("Account not found!");
}

void handle_withdraw(AccountArray *account_arr) {
    // Gets the dollars(almost identical to deposit)
    int dollars = get_dollars("Please enter how much you want to withdraw: ");
    long long to_withdraw = dollars_to_cents(dollars);
    int id = get_int("Please enter your id: ");

    // Finds the user account and validates it
    Account *user_acc = find_account(*account_arr, id);
    if (validate_find_account(user_acc)) {
        int withdraw_status = withdraw(user_acc, to_withdraw);

        switch (withdraw_status) {
            case TRANSACTION_OK:
                puts("Successfully withdrawn!");
                break;
            case TRANSACTION_INSUFFICIENT_FUNDS:
                puts("Not enough money!");
                break;
            case TRANSACTION_INVALID_AMOUNT:
                puts("Please enter a valid amount!");
                break;
        }
    }
    else
        puts("Account not found!");
}

void handle_transfer(AccountArray *account_arr) {
    int donor_acc_id = get_int("Please enter the id of the donor account: ");
    int receiver_acc_id = get_int("Please enter the id of thr receiver account: ");
    double dollars = get_dollars("Please enter the amount: ");
    long long to_transfer = dollars_to_cents(dollars);

    // Finds the account
    Account *donor_acc = find_account(*account_arr, donor_acc_id);
    Account *receiver_acc = find_account(*account_arr, receiver_acc_id);

    // If both accounts exist tries to transfer
    if (validate_find_account(donor_acc) && validate_find_account(receiver_acc)) {
        int transfer_status = transfer(donor_acc, receiver_acc, to_transfer);
        switch (transfer_status) {
            case TRANSACTION_OK:
                puts("Successfully transferred!");
                break;
            case TRANSACTION_INVALID_AMOUNT:
                puts("Please enter a valid number!");
                break;
            case TRANSACTION_INSUFFICIENT_FUNDS:
                puts("Donor doesn't have enough money!");
                break;
        }
    }
    // Informs user if neither accounts exist
    else if (!validate_find_account(donor_acc) && !validate_find_account(receiver_acc))
        puts("Neither accounts exist!");
    else if (!validate_find_account(donor_acc) && validate_find_account(receiver_acc))
        puts("Donor account doesn't exist!");
    else
        puts("Receiver account doesn't exist!");
}

void handle_add_acc(AccountArray *account_arr) {
    char name[100];
    printf("Please enter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    // Tries to add the account.
    int add_account_status = add_account(name, account_arr);

    switch (add_account_status) {
        case ACCOUNT_ADD_OK:
            break;
        case ACCOUNT_FULL_ERR:
            // Increases the capacity of the array, to fit more accounts
            account_arr->accounts = increase_array_capacity(account_arr, account_arr->accounts);

            // Adds the account
            add_account(name, account_arr);
            break;
        case NO_NAME_ERR:
            puts("Please enter a valid name!");
            break;
    }

    (account_arr->num_accounts)++;
    puts("Successfully added!");
    printf("Your id is: %d\n", account_arr->num_accounts);
}

void handle_print(AccountArray *account_arr) {
    int id = get_int("Please enter your id: ");
    Account *user_acc = find_account(*account_arr, id);

    // If account exists, prints it else informs the user
    if (validate_find_account(user_acc))
        print_account(user_acc);
    else
        puts("Invalid id or account doesn't exist.");
}