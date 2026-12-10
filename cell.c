#include <stdio.h>


int main(void) {
    int cell_mv;
    if (scanf("%d", &cell_mv) != 1) {     /* returns how many values it read */
        printf("Not a number\n");
        return 1;
    }
   else if (cell_mv < 3000 || cell_mv > 4200) {
        printf("INVALID\n");
    }
    else if (cell_mv < 3300) {
        printf("LOW\n");
    } else if (cell_mv < 3700) {
        printf("OK\n");
    } else if (cell_mv < 4100) {
        printf("GOOD\n");
    } else {
        printf("FULL\n");
    }
    return 0;
}