// string_c.c
#include "string_c.h"

void my_strcpy(char *dst, const char *src) {
    // copy byte-by-byte, including the terminating '\0'
    while ((*dst++ = *src++) != '\0') {
        /* nothing */
    }
}

void my_capitalize(char *str) {
    for (; *str; ++str) {
        if (*str >= 'a' && *str <= 'z') {
            *str = (char)(*str - ('a' - 'A'));  // subtract 32
        }
    }
}



  
