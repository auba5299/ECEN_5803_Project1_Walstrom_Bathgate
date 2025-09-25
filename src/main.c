#include "string_c.h"

int main(void) {
    static volatile char b[20] = {0};         // volatile: visible in debugger
    static const  char a[]     = "Hello world!";

    my_strcpy((char*)b, a);                    // dst = b, src = a
    my_capitalize((char*)b);                   // should become "HELLO WORLD!"

    // --- Put a breakpoint on the line below ---
    for (;;) { __asm volatile ("nop"); }       // idle here so you can inspect 'b'
}
