# Module 1 – String Copy (C Implementation)

This folder contains Audrey Walstrom’s contribution for Module 1:  
the **C string copy implementation** (`string_c.c` and `string_c.h`).  
Austin handled the assembly portion in a separate path.

## Build Evidence

The following memory summary comes from the linker map file, showing that the project built successfully:


==============================================================================

    Total RO  Size (Code + RO Data)                 1880 (   1.84kB)
    Total RW  Size (RW Data + ZI Data)              1656 (   1.62kB)
    Total ROM Size (Code + RO Data + RW Data)       1880 (   1.84kB)

==============================================================================


## Notes

- Built on macOS using the **Keil/Arm CMSIS-Toolbox** extension in VS Code.  
- Output map file saved to: `code_M1/stringC/build/stringC.map`.  
- This README provides provenance: confirms Audrey’s portion compiled successfully and integrates into the main project structure.

stringC portions have been tested on hardware.