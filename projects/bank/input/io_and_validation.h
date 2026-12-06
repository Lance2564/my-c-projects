#ifndef IO_AND_VALIDATION_H
#define IO_AND_VALIDATION_H

#include "../account/account.h"
#include <stdbool.h>

// Conversion functions
double cents_to_dollars(long long cents);
long long dollars_to_cents(double dollars);

// Validation functions
bool is_positive(long long num);
bool validate_find_account(Account *find_acc_result);
bool is_digit(char ch);
FloatConversionStuff validate_double(const char *num);

// Functions to get ints or doubles
double get_dollars(const char *prompt);
int get_int(const char *prompt);

// Print functions
void print_menu(void);
void print_account(const Account *account);

#endif