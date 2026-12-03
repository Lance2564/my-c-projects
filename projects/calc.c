#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void print_menu(void);
double get_double(const char *prompt);
bool isnum(char ch);

int main(void) {
    double first_num = 0;
    double second_num = 0;
    double result = 0;
    char operator = '\0';

    print_menu();

    printf("Please enter your operator: ");
    scanf(" %c", &operator);

    if (operator != '+' && operator != '-' && operator != '*' && operator != '/' && operator != '%' && operator != '^') {
        printf("Invalid operator!\n");
        return 1;
    }

    first_num = get_double("Please enter your first number: ");
    second_num = get_double("Please enter your second number: ");

    switch (operator) {
        case '+':
            result = first_num + second_num;
            break;
        case '-':
            result = first_num - second_num;
            break;
        case '*':
            result = first_num * second_num;
            break;
        case '/':
            result = first_num / second_num;
            break;
        case '%':
            if ((int)second_num == 0) {
                puts("Can't divide by zero!");
                return 1;
            }
            result = (int)first_num % (int)second_num;
            break;
        case '^':
            result = (int)first_num ^ (int)second_num;
            break;
    } // No default needed since operator check is already done above!

    printf("The result is: %g\n", result);

    return 0;
}

void print_menu(void) {
    puts("This is a calculator.");
    puts("Pick your operator(+, -, *, /, %, ^)");
    puts("A quick FYI");
    puts("^ is Bitwise XOR, % is modulo. And your numbers will be type casted to ints for both.");
}

double get_double(const char *prompt) {
    char input[256];

    do {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);
    } while (!isnum(input[0]));

    return strtod(input, NULL);
}

bool isnum(char ch) {
    int value_of_ch = ch - '0';

    return value_of_ch || ch == '-' || ch == '+' || ch == '.';
}