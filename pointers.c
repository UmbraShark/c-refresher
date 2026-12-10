#include <stdio.h>
#include <stddef.h>   /* size_t */
#include <assert.h>

typedef struct {
    int voltage_mv;
    int temp_c;
} cell_t;

void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void min_max(const int v[], size_t n, int *min, int *max)
{
    if (n == 0) {
        *min = 0;
        *max = 0;
        return;
    }

    *min = v[0];
    *max = v[0];

    for (size_t i = 1; i < n; i++) {
        if (v[i] < *min) {
            *min = v[i];
        }
        if (v[i] > *max) {
            *max = v[i];
        }
    }
}

size_t weakest_cell(const cell_t cells[], size_t n)
{
    if (n == 0) {
        return (size_t)-1;  /* no cells */
    }

    size_t weakest_index = 0;
    for (size_t i = 1; i < n; i++) {
        if (cells[i].voltage_mv < cells[weakest_index].voltage_mv) {
            weakest_index = i;
        }
    }
    return weakest_index;
}

int pack_ok(const cell_t cells[], size_t n, int max_temp_c){
    for (size_t i = 0; i < n; i++) {
        if (cells[i].temp_c > max_temp_c) {
            return 0;  /* not ok */
        }
    }
    return 1;  /* ok */
}

int main(void)
{
    /* swap: the caller's variables really change */
    int a = 1, b = 2;
    swap(&a, &b);
    assert(a == 2 && b == 1);

    int c = -7, d = -7;               /* equal values */
    swap(&c, &d);
    assert(c == -7 && d == -7);

    int e = 5;                        /* same variable twice: still works */
    swap(&e, &e);
    assert(e == 5);

    /* min_max */
    int min = 0, max = 0;

    const int v1[] = {3, 9, -2, 7};
    min_max(v1, 4, &min, &max);
    assert(min == -2 && max == 9);

    const int v2[] = {42};            /* one element: it is both min and max */
    min_max(v2, 1, &min, &max);
    assert(min == 42 && max == 42);

    const int v3[] = {-5, -1, -9};    /* all negative */
    min_max(v3, 3, &min, &max);
    assert(min == -9 && max == -1);

    const int v4[] = {4, 4, 4};       /* all equal */
    min_max(v4, 3, &min, &max);
    assert(min == 4 && max == 4);

    const int v5[] = {9, 1, 5};       /* min and max at the ends */
    min_max(v5, 3, &min, &max);
    assert(min == 1 && max == 9);

    min = 123;                        /* empty array: documented result 0, 0 */
    max = 123;
    min_max(v1, 0, &min, &max);
    assert(min == 0 && max == 0);

    /* weakest_cell */
    const cell_t pack[] = {
        {3700, 25},
        {3650, 31},
        {3810, 28},
        {3690, 45},
    };
    const size_t n_pack = sizeof pack / sizeof pack[0];   /* 4 */

    assert(weakest_cell(pack, n_pack) == 1);              /* 3650 mV */
    assert(weakest_cell(pack, 1) == 0);                   /* one cell */
    assert(weakest_cell(pack, 0) == (size_t)-1);          /* no cells */

    const cell_t tie[] = {{3600, 20}, {3500, 20}, {3500, 20}};
    assert(weakest_cell(tie, 3) == 1);                    /* tie: first one wins */

    const cell_t last[] = {{4000, 20}, {3900, 20}, {3100, 20}};
    assert(weakest_cell(last, 3) == 2);                   /* weakest at the end */

    /* pack_ok */
    assert(pack_ok(pack, n_pack, 50) == 1);   /* hottest is 45: ok */
    assert(pack_ok(pack, n_pack, 45) == 1);   /* exactly at the limit: still ok */
    assert(pack_ok(pack, n_pack, 44) == 0);   /* 45 > 44: not ok */
    assert(pack_ok(pack, 3, 40) == 1);        /* first 3 cells only: hottest is 31 */
    assert(pack_ok(pack, 0, 0) == 1);         /* no cells: nothing too hot */

    printf("All tests passed\n");
    return 0;
}