#include <stdio.h>

int main(void) {
    
    int speed = 50;
    int rpm = 2100;
    int battery = 87;
    int hours = 7;
    int minutes = 5;
    printf("Speed   |%6d km/h\n", speed);
    printf("RPM     |%6d\n", rpm);
    printf("Battery |%6d %%\n", battery);
    printf("Time    | %02d:%02d\n", hours, minutes);

    return 0;
}