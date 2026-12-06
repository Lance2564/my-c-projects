#ifndef HANDLERS_H
#define HANDLERS_H

#include "../account/account.h"

// Handlers
void handle_deposit(AccountArray *account_arr);
void handle_withdraw(AccountArray *account_arr);
void handle_transfer(AccountArray *account_arr);
void handle_add_acc(AccountArray *account_arr);
void handle_print(AccountArray *account_arr);

#endif