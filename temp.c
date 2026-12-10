#include <stdio.h>

int main(void) {
    int c1 = -40, c2 = 0, c3 = 37, c4 = 100;

    printf("%4d C | int: %4d F | double: %7.2f F | int 9/5 first: %4d F\n",
           c1, c1 * 9 / 5 + 32, (double)c1 * 9 / 5 + 32, c1 * (9 / 5) + 32);
    printf("%4d C | int: %4d F | double: %7.2f F | int 9/5 first: %4d F\n",
           c2, c2 * 9 / 5 + 32, (double)c2 * 9 / 5 + 32, c2 * (9 / 5) + 32);
    printf("%4d C | int: %4d F | double: %7.2f F | int 9/5 first: %4d F\n",
           c3, c3 * 9 / 5 + 32, (double)c3 * 9 / 5 + 32, c3 * (9 / 5) + 32);
    printf("%4d C | int: %4d F | double: %7.2f F | int 9/5 first: %4d F\n",
           c4, c4 * 9 / 5 + 32, (double)c4 * 9 / 5 + 32, c4 * (9 / 5) + 32);

    return 0;
}

/* My prediction for 37 C with int (before running):
 *   37 * 9 = ...
 *   ...    / 5 = ...
 *   ...    + 32 = ...
 *
 * Why some results differ (in my own words):
 *
 */
