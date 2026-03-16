#include "registers.h"

#include <ctype.h>

int parse_register(const char *name) {
    int value = 0;

    if (name == 0 || name[0] != 'x' || !isdigit((unsigned char)name[1])) {
        return -1;
    }

    for (int i = 1; name[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)name[i])) {
            return -1;
        }
        value = value * 10 + (name[i] - '0');
        if (value > 31) {
            return -1;
        }
    }

    return value;
}
