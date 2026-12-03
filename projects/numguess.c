#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int psuedo_rand(int min, int max);
double get_int(const char *prompt);
bool isnum(char ch);

int main(void) {

    srand(time(NULL)); // Random seed.

    int min_num = 0;
    int max_num = 99999999;
    int user_num;

    puts("Hello! Welcome to the number guessing game!");
    puts("You get infinite tries!");

    // Get the minimum and maxiumum number
    min_num = get_int("Enter the minimum number(or enter zero for the default): ");
    max_num = get_int("Enter the maximum number: ");

    puts("Before we start, the max number will be excluded!\n");

    // Setting the random number
    int random = psuedo_rand(min_num, max_num);

    // Main loop
    while (1) {
        printf("Enter your guess between %d - %d: ", min_num, max_num);
        scanf("%d", &user_num); // Takes user input and stores it in user_num

        if (user_num == random) {
            puts("Congrats!"); // Congratulates the user on getting the correct num
            break;
        }
        else if (user_num < random)
            puts("Too low!"); // Informs the user that their guess is too low
        else
            puts("Too high!"); // Informs the user that the guess is too high
    }

    return 0; // Returns 0, 0 means success.
}

int psuedo_rand(int min, int max) {
    int random;

    while ((random = rand() % max) < min) {
        random = rand() % max;
    }

    return random;
}

double get_int(const char *prompt) {
    char input[256];

    do {
        printf("%s", prompt);
        fgets(input, sizeof(input), stdin);
    } while (!isnum(input[0]));

    return strtod(input, NULL);
}

bool isnum(char ch) {
    int value_of_ch = ch - '0';

    return (value_of_ch >= 0 && value_of_ch <= 9) || ch == '-' || ch == '+' || ch == '.';
}