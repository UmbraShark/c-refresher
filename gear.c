#include <stdio.h>

int main(void)
{
	char g;

	if (scanf(" %c", &g) != 1) {
		return 1;
	}

	switch (g) {
	case 'P':
	case 'p':
		printf("Park\n");
		break;
	case 'R':
	case 'r':
		printf("Reverse\n");
		break;
	case 'N':
	case 'n':
		printf("Neutral\n");
		break;
	case 'D':
	case 'd':
		printf("Drive\n");
		break;
	default:
		printf("Invalid gear\n");
		break;
	}

	return 0;
}
