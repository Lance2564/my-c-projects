#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

double get_double(const char *prompt);
int get_int(const char *prompt);
bool isnum(char ch);
double calc_ci(int principal, double rate, int months);

int main(void) {
    int principal_cents = 0;
    double principal_dollars = 0;
    int rate = 0; // Here rate is rate of interest
    int months = 0;
    double ci = 0;
    double amount = 0;

    char currency;

    printf("Your currency: ");
    scanf("%c", &currency);

    // Principal
    principal_dollars = get_double("The principal(don't mention currency): ");
    principal_cents = round(principal_dollars * 100);

    // rate and months
    rate = get_double("The rate of interest(don't mention percentage): ");
    months = get_int("The months(mention in months): ");

    ci = calc_ci(principal_cents, rate, months);
    amount = principal_cents / 100.0 + ci;

    printf("Your compound interest is: %g%c\n OR IF YOU PREFER DETAILED %lf%c\n", ci, currency, ci, currency);
    printf("Your amount is: %g%c\n OR IF YOU PREFER DETAILED %lf%c\n", amount, currency, amount, currency);

    return 0;
}

double get_double(const char *prompt) {
    char input[256];

    do {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);
    } while (!isnum(input[0]));

    return strtod(input, NULL);
}

int get_int(const char *prompt) {
    char input[256];

    do {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);
    } while (!isnum(input[0]));

    return atoi(input);
}

bool isnum(char ch) {
    int value_of_ch = ch - '0';

    return (value_of_ch >= 0 && value_of_ch <= 9) || ch == '-' || ch == '+' || ch == '.';
}

double calc_ci(int principal, double rate, int months) { return (principal * (pow(1 + (rate / 100.0), (months / 12.0)) - 1)) / 100.0; }