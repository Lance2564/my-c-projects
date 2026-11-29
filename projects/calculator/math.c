#include "utils.h"
#include <math.h>

bool is_digit(char character) {
    int value_of_char = character - '0';

    return (value_of_char <= 9) && (value_of_char >= 0);
}

bool issign(char sign) {
    /* checks if a character is a sign. Shorter and more readable than a
    bazillion if (sign == '+' || sign == '-') */

    return (sign == '+') || (sign == '-');
}

bool isdecimal(char character) {
    /* returns true if a character is a period. Shorter than
    if (character == '.') and more readable. */

    return (character == '.');
}

bool isoperator(char operator) {
    /* Checks if a character is an operator, decided to use switch case
    rather than return operator == '+' || operator == '-' and so on,
    for readability reasons */

    switch (operator) {
        case '+':
        case '-':
        case '*':
        case '/':
        case '%':
        case '^':
            return true;
        default:
            return false;
    }
}

bool valid_num(char character) {
    /*  checks if a character is a digit, a sign or a . this is to help in identifying
    whether a character can be a part of a number */

    return is_digit(character) || issign(character) || isdecimal(character);
}

int get_precedence(char operator) {
    switch (operator) {
        case '/':
        case '*':
        case '%':
            return 2;
        default:
            return 1;
    }
}

double float_modulo(double first_num, double second_num) {
    /* Math stuff, essentially remainder of first_num and second_num is
    first_num - second_num * trunc(first_num / second_num). Here's an example

    87 % 42 = 87 - 42 * trunc(87 / 42) = 87 - 42 * 2 = 87 - 84 = 3, voila!
    That's the correct answer. Now we just implement that, but for doubles.*/

    // returns 0, on modulo by zero
    if (second_num == 0.0) {
        return 0.0;
    }

    double truncated_quotient = trunc(first_num / second_num);

    return first_num - (truncated_quotient * second_num);
}

void do_thing(double *result, double first_num, double second_num, char operator) {
    switch (operator) {
        case '+':
            *result = first_num + second_num;
            break;
        case '-':
            *result = first_num - second_num;
            break;
        case '*':
            *result = first_num * second_num;
            break;
        case '/':
            *result = first_num / second_num;
            break;
        case '%':
            *result = float_modulo(first_num, second_num);
            break;
        case '^':
            *result = (int)first_num ^ (int)second_num;
            break;
    }
}