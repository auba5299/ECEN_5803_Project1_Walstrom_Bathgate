/* Minimal stubs to avoid semihosting library pull-in when __use_no_semihosting is set.
 * Provide _sys_exit used by runtime exit paths so the linker is satisfied.
 */

#include <stdint.h>

void _sys_exit(int return_code)
{
    (void)return_code;
    /* Hang here instead of invoking semihosting. In a real application you might
     * reset the MCU or enter a low-power state. Keep this function simple so it
     * can be removed/adjusted by the user as needed.
     */
    while (1) {
        __asm__("wfi"); /* wait for interrupt to reduce power */
    }
}
