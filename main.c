__attribute__((naked)) void my_strcpy(const char *src, char *dst)
{    
__asm("loop:");  
	__asm("LDRB  r2, [r0]");  // Load byte into r2 from memory pointed to by r0 (src pointer)
	__asm("ADDS  r0, #1 ");   // Increment src pointer
	__asm("STRB  r2, [r1] "); // Store byte in r2 into memory pointed to by (dst pointer)
	__asm("ADDS  r1, #1 ");   // Increment dst pointer
	__asm("CMP   r2, #0 ");   // Was the byte 0?
	__asm("BNE   loop ");     // If not, repeat the loop
	__asm("BX    lr ");       // Else return from subroutine
}

__attribute__((naked)) void my_capitalize(char *str)
{
__asm("cap_loop:");
	__asm("LDRB  r1, [r0]");    // Load byte into r1 from memory pointed to by r0 (str pointer)
	__asm("CMP   r1, #'a'-1 "); // compare it with the character before 'a'
	__asm("BLS   cap_skip");    // If byte is lower or same, then skip this byte
	
	__asm("CMP   r1, #'z' ");   // Compare it with the 'z' character
	__asm("BHI   cap_skip ");   // If it is higher, then skip this byte
	
	__asm("SUBS  r1,#32 ");     // Else subtract out difference to capitalize it
	__asm("STRB  r1, [r0] ");   // Store the capitalized byte back in memory
	
	__asm("cap_skip:");
	__asm("ADDS  r0, r0, #1 ");  // Increment str pointer
	__asm("CMP   r1, #0 ");     // Was the byte 0?
	__asm("BNE   cap_loop ");   // If not, repeat the loop
	__asm("BX    lr ");         // Else return from subroutine
}

int main(void)
{
	const char a[] = "Hello world!";
	char b[20];

	my_strcpy(a, b);
	my_capitalize(b);
	
	while (1);
}

  
