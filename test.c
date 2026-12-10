#include <stdio.h>

typedef struct {
    int voltage_mv;
    int temp_c;
} cell_t;


void cell_print(const cell_t *c)  /* pass the address, read-only */
{
    printf("%d mV, %d C\n", c->voltage_mv, c->temp_c);   /* arrow: through a pointer */
}


int main(void)
{
    cell_t c1 = { 3700, 25 };
    c1.temp_c = 28;                   /* dot: access through a variable */

    cell_print(&c1);
}