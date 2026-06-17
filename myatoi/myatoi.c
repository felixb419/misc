#include "myatoi.h"

#include <limits.h>
#include <stdint.h>

#define IS_DIGIT(ch) ((ch >= '0') && (ch <= '9'))

int myAtoi(char *s, int base) {
    // skip leading spaces
    while (*s == ' ') {
        s++;
    }

    // handle signs
    int sign = 0;
    if (*s == '+') {
        s++;

    } else if (*s == '-') {

        sign = 1;
        s++;
    }

    // leading zeros are handled in the main loop

    long res = 0;
    for (int i = 0; IS_DIGIT(s[i]); i++) {

        int digit = s[i] - '0';

        if (res > INT_MAX / 10 ||
            ((res == INT_MAX / 10) && digit > (sign ? 8 : 7))) {
            return sign ? INT_MIN : INT_MAX;
        }

        res = res * base + digit;
    }

    return (int)(sign ? -res : res);
}
