#include "../code_M1/stringC/src/string_c.h"  // ensure correct relative path to header


/* Tell the C runtime/linker not to pull semihosting support */
__asm__(".global __use_no_semihosting\n\t");


int main(void) {
 
    static volatile char b[20] = {0};         // volatile: visible in debugger
    static const  char a[]     = "Hello world!";

    my_strcpy((char*)b, a);                   // dst = b, src = a
    my_capitalize((char*)b);                  // should become "HELLO WORLD!"

    // --- Put a breakpoint on the line below ---
    // idle here so you can inspect 'b'
}


/* Provide a minimal _sys_exit so the runtime doesn't pull semihosting when
 * __use_no_semihosting is present. This implementation simply loops; you may
 * replace it with a reset or low-power handling as appropriate for your board.
 */
void _sys_exit(int return_code)
{
    (void)return_code;
    while (1) {
        __asm__("wfi");
    }
}
