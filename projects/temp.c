#include <inttypes.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void print_menu(void);
double get_double(const char *prompt);
int get_int(const char *prompt);
bool isnum(char ch);
double fahr_to_celsius(double fahr);
double celsius_to_fahr(double celsius);

int main(void) {
    int choice = 0;
    double fahrenheit;
    double celsius;

    print_menu();

    choice = get_int("Please enter your choice(1 or 2) ");

    switch (choice) {
        case 1:
            celsius = get_double("Please enter your temperature(don't mention units!!) ");

            fahrenheit = celsius_to_fahr(celsius);

            printf("The temperature in fahrenheit is %lf\n", fahrenheit);
            break;
        case 2:
            fahrenheit = get_double("Please enter your temperature(don't mention units!!) ");

            celsius = fahr_to_celsius(fahrenheit);

            printf("The temperature in celsius is %lf\n", celsius);
            break;
        default:
            puts("Please enter a valid choice!");
    }

    return 0;
}

void print_menu(void) {
    puts("Temperature converter");
    puts("1. Celsius to Fahrenheit");
    puts("2. Fahrenheit to Celsius");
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

double fahr_to_celsius(double fahr) {
    /* formula is fahr * 9 / 5 + 32*/

    return fahr * 9.0 / 5.0 + 32;
}

double celsisus_to_fahr(double celsius) {
    /* formula is (celsius - 32) * 5 / 9*/

    return (celsius - 32) * (5.0 / 9.0);
}