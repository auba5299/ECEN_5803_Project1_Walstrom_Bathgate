/**
 * @file    my_sqrt.s
 * @brief   Efficient integer square root using bisectional method (pure assembly).
 * @author  Austin Bathgate
 * @date    2025-09-22
 * 
 * @details
 * This file implements a pure ARM assembly routine to compute the integer square root
 * of any 32-bit unsigned value using the bisectional method. The algorithm prioritizes
 * speed by operating entirely in registers and RAM, using six registers (r0–r5).
 * 
 * Registers r0–r3 are managed by the compiler under AAPCS (Arm Procedure Call Standard),
 * while r4 and r5 must be manually pushed to the stack before function entry and popped
 * before return.
 * 
 * @par Register Usage
 * - r0: value — input argument (32-bit unsigned integer)
 * - r1: square — square of the midpoint
 * - r2: ans — best estimate of square root (returned unless exact match)
 * - r3: low — lower bound of search range
 * - r4: high — upper bound of search range
 * - r5: mid — midpoint estimate (returned on exact match)
 * 
 * @par Functional Overview
 * The function searches between 0 and 2^16 (maximum square root of a 32-bit value),
 * estimating a midpoint and comparing its square to the input. It exits either on:
 * - Direct equality (returns `mid`)
 * - Lower bound exceeding upper bound (returns `ans`)
 * 
 * The result is always the integer component of the square root (i.e., rounded down).
 * 
 * @note
 * This implementation avoids using a `done` flag by directly returning `mid` on equality.
 * It differs slightly from textbook examples in its exit condition handling.
 * 
 * @par Resources
 * Based on standard bisectional square root algorithms, adapted for ARM assembly.
 * Written with reference to AAPCS and STM32F4 register conventions.
 * 
 * @par C Integration Notes
 * Declare this function in C as:
 * ```c
 * uint32_t my_sqrt(uint32_t value);
 * ```
 * to ensure proper bounds and calling convention.
 */
//SETUP
.syntax unified 			//unify thumb and arm instructions into unified assembly syntax
.thumb						//use thumb instruction set (m4 thumb only)
.global my_sqrt				//allow external access of my_sqrt
.type my_sqrt, %function	//declare my_sqrt is a function
		
//CONSTANTS AND REGISTER ALIASES
.equ HIGH_LIMIT, 65536
		
my_sqrt:						//function start
	CMP R0, #0					//if 0, get outta here
	BEQ zero_value
	//caller preservation
	PUSH {R4, R5, LR}			//save registers to use beyond r3, saving LR just as good practice but unnecessary for non-nested
	
	//square root bound initialization
	MOV R3, #0					//set lower bound to 0 (MOV for 0-255)
	LDR R4, =HIGH_LIMIT 	    //set upper bound (LDR for extended range)

loop_start:						//bisectional loop start
    CMP R3, R4					//compare low and high and
	BGT loop_end				//if low greater than high, branch to end
	
	ADD R5, R3, R4				//add low and high point
	LSR R5, R5, #1				//divide by 2 to get midpoint
	MUL R1, R5, R5				//square midpoint
	
	CMP R1, R0					//compare and results are all for arg1 compared to arg2
	BEQ equal					//if square = value, branch
	BLT square_less				//if square < value
								//else square must be > value
	
square_greater:					//placed first to alow run in on condition avoiding extra jump
	SUB R4, R5, #1				//if square is greater than mid, high = mid - 1
	B loop_start
square_less:	
	MOV R2, R5					//ans = mid (always below high by 1 for return)
	ADD R3, R5, #1
	B loop_start	
equal:							//placed last to avoid extra branch on equal case
	MOV R2, R5					//answer = mid	
loop_end:						//loop complete, prepare for return
	MOV R0, R2					//place answer into return register, r0
	POP {R4, R5, LR}			//restore non scratch registers and link register
zero_value:
	BX LR						//proper branch and link with exchange 