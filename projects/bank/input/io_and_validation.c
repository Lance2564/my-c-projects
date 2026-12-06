#include "io_and_validation.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

double cents_to_dollars(long long cents) { return cents / 100.0; }

long long dollars_to_cents(double dollars) { return (long long)round(dollars * 100.0); }

bool is_positive(long long num) { return num > 0; }

bool validate_find_account(Account *find_acc_result) {
    // Checks if find account returned NULL
    return (find_acc_result != NULL);
}

bool is_digit(char ch) {
    int value_of_char = ch - '0';
    return value_of_char <= 9 && value_of_char >= 0;
}

FloatConversionStuff validate_double(const char *num) {
    int str_length = strlen(num);
    int decimal_index = strcspn(num, ".");

    if ((str_length == decimal_index) && (is_digit(num[0])))
        return NO_DECIMAL;
    else if (is_digit(num[0]))
        return SAFE;
    else
        return INVALID_INPUT;
}

double get_dollars(const char *prompt) {
    char dollar_str[50];
    int verdict;

    while (1) {
        printf("%s", prompt);
        fgets(dollar_str, sizeof(dollar_str), stdin);

        dollar_str[strcspn(dollar_str, "\n")] = '\0'; // removes newline

        verdict = validate_double(dollar_str);

        switch (verdict) {
            case SAFE:
            case NO_DECIMAL:
                return strtod(dollar_str, NULL);
            case INVALID_INPUT:
                continue;
        }
    }
}

int get_int(const char *prompt) {
    char input[50];

    while (1) {
        printf("%s", prompt);               // Prints the prompt
        fgets(input, sizeof(input), stdin); // Gets user input and stores it in input

        input[strcspn(input, "\n")] = '\0'; // Removes newline

        if (is_digit(input[0])) // If the first digit is a number
            return atoi(input); // returns the integer after converting the string into an int
        else
            continue;
    }
}

void print_menu(void) {
    putchar('\n');
    puts("Welcome to Lance Bank!");
    puts("1. Deposit Money");
    puts("2. Withdraw Money");
    puts("3. Transfer Money");
    puts("4. Add Account");
    puts("5. Print Account Details");
    puts("6. Exit");
    putchar('\n');
}

void print_account(const Account *account) { printf("Id: %d, Name: %s, Balance: %.2lf \n", account->id, account->name, cents_to_dollars(account->balance)); }
