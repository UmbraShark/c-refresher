#include <stddef.h>   /* size_t */
#include <stdio.h>
#include <string.h>   /* strcmp, strlen: to check our own versions */
#include <limits.h>   /* UINT_MAX */
#include <assert.h>

size_t my_strlen(const char s[])
{
    size_t len = 0;
    while (s[len] != '\0') {
        len++;
    }
    return len;
}

void to_upper(char s[])
{
    for (size_t i = 0; s[i] != '\0'; i++) {
        if (s[i] >= 'a' && s[i] <= 'z') {
            s[i] = s[i] - 'a' + 'A';   /* same position in the upper-case range */
        }
    }
}

/* Returns 0..9 for '0'..'9', -1 for any other character. */
int parse_digit(char c)
{
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    return -1;
}

/* Parses a decimal number made only of digits.
 * Returns 0 and writes *out on success.
 * Returns -1 (and leaves *out unchanged) if the string is empty,
 * contains a non-digit, or is larger than UINT_MAX. */
int parse_uint(const char s[], unsigned int *out)
{
    unsigned int result = 0;

    if (s[0] == '\0') {
        return -1;                                  /* empty string */
    }
    for (size_t i = 0; s[i] != '\0'; i++) {
        int digit = parse_digit(s[i]);
        if (digit < 0) {
            return -1;                              /* non-digit character */
        }
        /* result * 10 + digit must stay <= UINT_MAX.
         * Check before computing, because unsigned arithmetic wraps silently. */
        if (result > (UINT_MAX - (unsigned int)digit) / 10) {
            return -1;                              /* too large */
        }
        result = result * 10 + (unsigned int)digit;
    }
    *out = result;
    return 0;
}

size_t count_words(const char s[])
{
    size_t count = 0;
    int in_word = 0;

    for (size_t i = 0; s[i] != '\0'; i++) {
        if (s[i] == ' ' || s[i] == '\t' || s[i] == '\n') {
            in_word = 0;
        } else if (!in_word) {
            count++;
            in_word = 1;
        }
    }
    return count;
}

int main(void)
{
    /* my_strlen: compare with the real strlen */
    assert(my_strlen("") == 0);
    assert(my_strlen("a") == 1);
    assert(my_strlen("can bus 2.0") == 11);
    assert(my_strlen("can bus 2.0") == strlen("can bus 2.0"));

    /* to_upper */
    char s1[] = "can bus 2.0";
    to_upper(s1);
    assert(strcmp(s1, "CAN BUS 2.0") == 0);

    char s2[] = "ABC 123!";             /* nothing to change */
    to_upper(s2);
    assert(strcmp(s2, "ABC 123!") == 0);

    char s3[] = "";
    to_upper(s3);
    assert(strcmp(s3, "") == 0);

    /* parse_digit: the two ends, and the characters just outside them */
    assert(parse_digit('0') == 0);
    assert(parse_digit('5') == 5);
    assert(parse_digit('9') == 9);
    assert(parse_digit('/') == -1);     /* just before '0' in ASCII */
    assert(parse_digit(':') == -1);     /* just after '9' in ASCII */
    assert(parse_digit('a') == -1);

    /* parse_uint */
    unsigned int out = 0;
    assert(parse_uint("12345", &out) == 0);
    assert(out == 12345);
    assert(parse_uint("0", &out) == 0);
    assert(out == 0);
    assert(parse_uint("4294967295", &out) == 0);   /* UINT_MAX: still fits */
    assert(out == UINT_MAX);

    out = 7;                                       /* must stay 7 on every error */
    assert(parse_uint("", &out) == -1);
    assert(parse_uint("12a", &out) == -1);
    assert(parse_uint("-5", &out) == -1);
    assert(parse_uint(" 12", &out) == -1);
    assert(parse_uint("4294967296", &out) == -1);  /* UINT_MAX + 1: overflow */
    assert(parse_uint("99999999999", &out) == -1);
    assert(out == 7);

    /* count_words */
    assert(count_words("can bus 2.0") == 3);
    assert(count_words("") == 0);
    assert(count_words("   ") == 0);
    assert(count_words("  can   bus  ") == 2);
    assert(count_words("can\tbus\n") == 2);

    printf("All tests passed\n");
    return 0;
}
