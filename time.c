#include<stdio.h>

int main(void) {
    /* exercise 1
    int  total_seconds = 59;
    int hours = total_seconds / 3600;
    int minutes = (total_seconds % 3600) / 60;
    int seconds = total_seconds % 60;
    printf("%d:%02d:%02d\n", hours, minutes, seconds);*/
 //exercise 2
    int  temp_C = -40;
    double temp_F = ((double)temp_C * 9/5) + 32;

    printf("Temperature in Celsius: %d°C\n", temp_C);
    printf("Temperature in Fahrenheit: %.2f°F\n", temp_F);

    return 0;
}