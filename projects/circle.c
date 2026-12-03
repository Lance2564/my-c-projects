#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

double get_double(const char *prompt);
bool isnum(char ch);
double calc_area(double radius);
double calc_surface_area(double radius);
double calc_volume(double radius);

#define PI 3.1415926535897932385 // An approximate value of PI

int main(void) {

    double radius = 0;
    double area = 0;
    double surface_area = 0;
    double volume = 0;

    radius = get_double("Please enter the radius of your sphere(don't mention units): ");

    area = calc_area(radius);
    surface_area = calc_surface_area(radius);
    volume = calc_volume(radius);

    printf("Its area is %g\n", area);
    printf("Its surface area is %g\n", surface_area);
    printf("Its volume is %g\n", volume);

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

bool isnum(char ch) {
    int value_of_ch = ch - '0';

    return (value_of_ch >= 0 && value_of_ch <= 9) || ch == '-' || ch == '+' || ch == '.';
}

double calc_area(double radius) {
    /* The area of a circle is pi * (r ^ 2).*/
    return PI * pow(radius, 2);
}

double calc_surface_area(double radius) {
    /* The surfacea area of a sphere is 4 * pi * r ^ 2*/

    return 4 * PI * pow(radius, 2);
}

double calc_volume(double radius) {
    /* The area of a sphere is (4 * pi * r ^ 3) / 3 */
    return 4 * PI * pow(radius, 3);
}
