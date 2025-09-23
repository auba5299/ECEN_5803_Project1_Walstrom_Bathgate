 // Name:    my_sqrt.s
 // Purpose: Perform an efficient square root on any 32 bit unsigned number. 
 // Author: Austin Bathgate
 // Last Date Modified: 2025-09-22

//ASSEMBLY STRUCTURE BRIEF
 // This file contains a pure assembly square root function using the bisectional method. It primarily uses 
 // RAM to prioritize speed at the cost of using 6 registers (r0-r5). r0-r3 are handles by the compiler using 
 // AAPCS (Arm Procedure Call Standard) but r4-r5 must be pushed to te stack prior to function entry and popped
 // off the stack before return. 
//REGISTER STRUCTURE
 // Until function return, the foillowing register stack is used:
 // 		r0: value - the single 32 bit unsigned argument passed to find the square root of
 //		r1: square - intermediate variable which is square of the midpoint
 //		r2: ans - best estimate of square root, becomes the return value for all cases except a direct equaity
 //		r3: low - low side estimate of the square root
 //		r4: high - high side estimaete of the square root
 //		r5: mid - middlepoint estimate of the square root, becomes return on direct equality case
//FUNCTIONAL BRIEF
 // Here a integer square root is found from any 32 bit unsigned number. The function estimates the value between the 
 // highest square root (2^16) of a 32 bit number and 0. It will estimate a middle point and return on direct equality, or on nest estimate.
 // From the function flow the 2 exit conditions are direct equality or when the lower bound passed the upper bound. Note that using this bisectional
 // method, the value returned will alway be the integer component (i.e. round down to closest whole number approximation).
//RESOURCES 
 // This function is based on the standard bisectional approach and slightly differes in exit condition from that in the example. Instead of having a
 // done variable I handle the equality case with outputting mid directly. Spent quite some time reading up on assembly so hopefully this is done well. 
 //NOTE: .s is not .asm, some other convention:(
//C-Transfer Notes
 // Declare as a unsigned I/O when declaring in c for proper bounds, uint_32 is best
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