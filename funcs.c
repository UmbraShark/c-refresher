#include <assert.h>

enum {
	INVALID = 0,
	LOW = 1,
	OK = 2,
	GOOD = 3,
	FULL = 4
};

int max2(int a, int b)
{
	return a > b ? a : b;
}

int max3(int a, int b, int c)
{
	return max2(max2(a, b), c);
}

int is_leap_year(int year)
{
	return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

int clamp(int value, int low, int high)
{
	if (value < low) return low;
	if (value > high) return high;
	return value;
}

/* R1 voltage bands in millivolts. */
int cell_state(int mv)
{
	if (mv < 0) return INVALID;
	if (mv < 3300) return LOW;
	if (mv < 3600) return OK;
	if (mv < 4000) return GOOD;
	return FULL;
}

int main(void)
{
	assert(max3(1, 2, 3) == 3);
	assert(max3(9, 2, 3) == 9);
	assert(max3(-1, -8, -3) == -1);
	assert(max3(4, 7, 7) == 7);

	assert(is_leap_year(2000));
	assert(!is_leap_year(1900));
	assert(is_leap_year(2024));
	assert(!is_leap_year(2023));

	assert(clamp(5, 0, 10) == 5);
	assert(clamp(-1, 0, 10) == 0);
	assert(clamp(11, 0, 10) == 10);
	assert(clamp(0, 0, 10) == 0);

	assert(cell_state(-1) == INVALID);
	assert(cell_state(3299) == LOW);
	assert(cell_state(3300) == OK);
	assert(cell_state(3600) == GOOD);
	assert(cell_state(4000) == FULL);
	return 0;
}
