#include <stdio.h>


int main(void) {

    int cell_mv = 3000;
    while (cell_mv <= 4200) {
        printf("%d mV   ", cell_mv);
        if (cell_mv < 3300) {
            printf("LOW\n");
        } else if (cell_mv < 3700) {
            printf("OK\n");
        } else if (cell_mv < 4100) {
            printf("GOOD\n");
        } else {
            printf("FULL\n");
        }
        cell_mv += 100;
    }

    return 0;
}