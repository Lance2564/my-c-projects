#include "./account/account.h"
#include "./handlers/handlers.h"
#include "./input/io_and_validation.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 10

int main(void) {
    int choice; // User choice(1 - 6)

    AccountArray accounts = {malloc(INITIAL_CAPACITY * sizeof(Account)), 0, INITIAL_CAPACITY};

    if (accounts.accounts == NULL) {
        puts("Something went terribly wrong!");
        return 1;
    }

    LookupTable dispatch[5] = {
        {DEPOSIT, handle_deposit}, {WITHDRAW, handle_withdraw}, {TRANSFER, handle_transfer}, {ADD_ACC, handle_add_acc}, {PRINT, handle_print},
    };

    while (1) {
        print_menu();
        choice = get_int("Please enter your choice(1 - 6): "); // Takes user choice

        if (choice == EXIT)
            break;

        if (!(choice <= PRINT && choice >= DEPOSIT)) {
            puts("Please enter a valid choice!");
            continue;
        }

        AccountAction function = dispatch[choice - 1].function;
        function(&accounts);
    }

    // Cleanup
    free(accounts.accounts);
    accounts.accounts = NULL;

    return 0;
}
