#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>

typedef enum { HIGH_PRECEDENCE = 2, LOW_PRECEDENCE = 1 } Precedence;

// math.c functions

// oper instead of operator, since apparently operator throws "expected a type" error
bool is_digit(char character);
bool issign(char sign);
bool isdecimal(char character);
bool isoperator(char oper);
bool valid_num(char character);
int get_precedence(char oper);
double float_modulo(double first_num, double second_num);
void do_thing(double *result, double first_num, double second_num, char oper);

// utils.c functions
double eval(const char *expression);
void string_num_array_to_double_num_array(char original_array[500][500], double new_array[500], int size);
void push_left_double(double arr[], int *max_size, int index_to_combine);
void push_left_char(char arr[], int *max_size, int index_to_combine);
void put_stuff_in_arrays(char num_arr[500][500], char operator_arr[], int *num_count, int *oper_count, const char *string);

#endif
