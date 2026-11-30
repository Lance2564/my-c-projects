#include "utils.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

double eval(const char *expression) {
    char numbers[500][500] = {"\0"}; // An array of 500 numbers(capacity of 500 digits) to store your stupidly long math questions
    char operators[499] = {'\0'};    // An array of 500 - 1 operators to store all your operators
    double values[500] = {0};

    // sets num count and operator count to 0, to avoid undefined behaviour
    int num_count, operator_count; // num count and operator count keep track on how many numbers and operators there are
    num_count = operator_count = 0;

    put_stuff_in_arrays(numbers, operators, &num_count, &operator_count, expression);

    string_num_array_to_double_num_array(numbers, values, num_count);

    // loop to solve high precedence operators first
    int i = 0;
    double temp_result;
    while (i < operator_count) {
        if (get_precedence(operators[i]) == HIGH_PRECEDENCE) {
            do_thing(&temp_result, values[i], values[i + 1], operators[i]);
            values[i] = temp_result;

            push_left_double(values, &num_count, i + 1);
            push_left_char(operators, &operator_count, i);
        }
        else
            i++;
    }

    // low precedence time
    i = 0;
    while (i < operator_count) {
        do_thing(&temp_result, values[i], values[i + 1], operators[i]);
        values[i] = temp_result;

        push_left_double(values, &num_count, i + 1);
        push_left_char(operators, &operator_count, i);
    }

    return values[0]; // finally returns the ending value
}

void string_num_array_to_double_num_array(char original_array[500][500], double new_array[500], int size) {
    for (int i = 0; i < size; i++) {
        new_array[i] = strtod(original_array[i], NULL);
    }
}

void push_left_double(double arr[], int *arr_size, int index_to_combine) {
    int j;

    for (j = index_to_combine; j < *arr_size - 1; j++) {
        arr[j] = arr[j + 1];
    }

    (*arr_size)--;
}

void push_left_char(char arr[], int *arr_size, int index_to_combine) {
    int j;

    for (j = index_to_combine; j < *arr_size - 1; j++) {
        arr[j] = arr[j + 1];
    }

    (*arr_size)--;
}

void put_stuff_in_arrays(char num_arr[500][500], char operator_arr[], int *num_count, int *oper_count, const char *string) {
    while (*string != '\0') {
        char current_char = *string; // current_char for better readability and speed

        if (current_char == ' ' || current_char == '\n' || current_char == '\t') {
            string++;
            continue;
        }

        // time to handle brackets
        if (current_char == '(') {
            int recursion_depth = 1;        // How many bracketed expressions we're dealing with
            const char *start = string + 1; // From where we start looking at numbers
            const char *end = start;        // The end, currently set at start

            // while loop to keep looping until the expression has been solved
            while (*end != '\0' && recursion_depth > 0) {
                if (*end == '(')
                    recursion_depth++; // increases the recursion depth when a new bracket is found
                else if (*end == ')')
                    recursion_depth--; // decreases it if the closing bracket is found

                if (recursion_depth > 0)
                    end++; // increases the end till ) is found
            }

            size_t expr_length = end - start; // length of expression the bracketed expression
            char bracket_expr[500];           // array to store that expression

            // sets length of expression to the amount of bytes bracket__expr uses
            if (expr_length >= sizeof(bracket_expr))
                expr_length = sizeof(bracket_expr);

            // copies everything from start, to bracket_expr
            memcpy(bracket_expr, start, expr_length);
            bracket_expr[expr_length] = '\0';

            // Finds the result and stores it in num_array.
            double sub_result = eval(bracket_expr);
            snprintf(num_arr[*num_count], sizeof(bracket_expr), "%g", sub_result);

            // sets string to end + 1, so that the rest of the expression can be calculated
            string = end + 1;
            continue;
        }

        // since we're allowing negative numbers, this helps check if it's 5 * -4 or 5 - 4.
        bool is_num_sign = (valid_num(current_char)) && (*oper_count == *num_count);

        /* If it's the sign of a number, and the number is valid, i.e
        it's either a digit, a sign, or a decimal
        do the following if block */

        if (is_num_sign && valid_num(current_char)) {
            // the digits in the number being worked on, helps keep track
            int digits_in_current_number = 0;

            /* this while loop, loops through *string for as long as *string
            is a valid number and stores it in an appropriate index,
            allowing support for multi-digit numbers */

            while (valid_num(*string))
                num_arr[*num_count][digits_in_current_number++] = *(string++); // 1234

            num_arr[*num_count][digits_in_current_number] = '\0';
            (*num_count)++;

            // restarts the loop once the number has been assigned
            continue;
        }

        // if it is an operator, store it in the operator array
        if (isoperator(current_char)) {
            operator_arr[(*oper_count)++] = current_char;
            string++;
        }
        else
            string++;
    }
}
