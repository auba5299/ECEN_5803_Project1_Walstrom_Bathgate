#include "../code_M1/stringC/src/string_c.h"  // ensure correct relative path to header


/* Tell the C runtime/linker not to pull semihosting support */
__asm__(".global __use_no_semihosting\n\t");


int main(void) {
    static volatile char b[20] = {0};         // volatile: visible in debugger
    static const  char a[]     = "Hello world!";

    my_strcpy((char*)b, a);                    // dst = b, src = a
    my_capitalize((char*)b);                   // should become "HELLO WORLD!"

    // --- Put a breakpoint on the line below ---
    for (;;) { __asm volatile ("nop"); }       // idle here so you can inspect 'b'
}

void _sys_exit(int return_code)
{
    (void)return_code;
    while (1) {
        __asm__("wfi");
    }
}
