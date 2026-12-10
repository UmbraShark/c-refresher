#include <stdio.h>

int main(void) {
    int i = 0;
    int max = 0;
    int sum = 0;
    int count = 0;
    while (1)
    {
        if (scanf("%d", &i) != 1) {     
            printf("Not a number\n");
            break;
        }
        else if (i == 0){
            break;
        }
        else    
        {
            if (count == 0 || i > max){   /* the first number is always the max so far */
            max = i;
            }
            sum += i;
            count++;
        }
        

    }
    if (count == 0) {
        printf("No numbers entered\n");
    } else {
        printf("Number of inputs: %d Max number: %d, Sum: %d\n", count, max, sum);
    }

    return 0;
}