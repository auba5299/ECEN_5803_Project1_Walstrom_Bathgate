// string_c.c — definitions
#include "string_c.h"

void my_strcpy(char *dst, const char *src) {
    while ((*dst++ = *src++) != '\0') { /* copy including '\0' */ }
}

void my_capitalize(char *str) {
    for (; *str; ++str) {
        if (*str >= 'a' && *str <= 'z') {
            *str = (char)(*str - ('a' - 'A'));
        }
    }
}
