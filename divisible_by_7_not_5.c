
#include <stdio.h>

int main(void) {
    int counter = 0;
    for (int i = 1; i <= 1000; i++) {
        if (i % 7 == 0 && i % 5 != 0) {
            printf("%d\n", i);
            counter++;
        }
    }
    printf("Total numbers divisible by 7 but not by 5: %d\n", counter);
    return 0;
}
       