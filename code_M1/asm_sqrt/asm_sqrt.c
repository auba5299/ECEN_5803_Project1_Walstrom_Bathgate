/**
 * @file		asm_sqrt.c
 * @brief		This is a test file containing test cases for my team's assembly integer square root function. 
 
 * @details More can be found on this square root function in its assembly file header, but it was allocated to i/o a 32 bit unsigned number 
 * to ensure the inputs are valid. We are not working with imaginary numbers! 
 * 
 * This file will also print the debug session to the terminal using UART2 at 115200-8-N-1 to display results. This UART is configured by first using the system
 * clock configuration file from the example code and the example UART2 functions. Both have copyrights noted on their headers and I analyzed in depth to understand
 * them before integrating. System time is also printed using the sysTick timer from my old PES code, again noted in the header. This is just to get a head start
 * on getting system time running. Also can be used for timing of subroutines with the API made up in sys_tick.h.
 * 
 * @author Austin Bathgate
 * @date   9/22/2025
 */
 
 /* This file is part of the uVision/ARM development tools.
 * This software may only be used under the terms of a valid, current,
 * end user licence from KEIL for a compatible version of KEIL software
 * development tools. Nothing else gives you the right to use this software.
 *
 * This software is supplied "AS IS" without warranties of any kind.
 *
 * Copyright (c) 2015 Keil - An ARM Company. All rights reserved.
 */


//LIBRARY INCLUDES
#include <stdio.h>				//For standard I/O				
#include <stdint.h>				//For specific typedefs

#include "sys_tick.h"
#include "stm32f4xx.h"   	// Device header - for remapping print output
#include "stdout_USART.h"	// UART config

//FILE / FUNCTION INCLUDES
/**
 *	@brief 		My square root function from my assembly file (my_sqrt.s) to find the integer 
 *	square root of any unsigned 32 bit unsigned number
 *  @param		x		The input, number to find the square root of.
 *  @return		uint32_t representation of the integer square root of x.
 *  @detail 	Please see the associated assembly file (my_sqrt.s) or its documentation for more detail. 
 *  @author 	Austin Bathgate
 *  @date			2025-09-22
 *  @see      my_sqrt.s
 *	
 */
extern uint32_t my_sqrt(uint32_t x);		

//IN FILE FUNCTION PROTOTYPES
void SystemCoreClockConfigure(void);		//Prototype for function at end to set up oscs and bus timing

//MAIN
/**
 *	@brief				main function which will run a test bed of test cases on my_sqrt() outputting them to the terminal via UART2 at 
 *	115200-8-N-1
 *  @description  This function will run various test cases including those already in repo and those requested in the module 1 document. 
 *  It then uses the system printf() calls remapped to UART2 to show the expected and actual results for single calculations, and summation for the 
 *  loop. It also prints out system time and implements 1s delays between test groups as a start to begin working with the sysTick timer. 
 *  @author				Austin Bathgate
 *  @date 				2025-09-22
*/
int main (void) {
	//INITIALIZATIONS - system inits in startup file, clocks as below for example printf()
	SystemCoreClockConfigure();		//configure clocks as used in example project
	SystemCoreClockUpdate();			//update core clock configuration from prior operation
	stdout_init();								//setup UART2 using Keil example function
	init_10ms_sys_tick();							//84MHz clock, 84E3 ticks, 1ms tick, begin clock, interrupt on
	
	//TEST SQUARE ROOT FUNCTION
	//Note: allowing long since a test file and not a overall main file
	volatile int r, j = 0;
	int i;
	printf("Begin single tests inside project...\n\r");
	r = my_sqrt(0);   // Should be 0
	printf("Calculated integer sq-root of 0 is %u, proper value is 0.\n\r", r);
	r = my_sqrt(25);  // Should be 5
	printf("Calculated integer sq-root of 25 is %u, proper value id 5.\n\r", r);
	r = my_sqrt(133); // Should be 11
	printf("Calculated integer sq-root of 133 is %u, proper value is 11.\n\r", r);
	printf("End test cases already existing in codebase.\n\r");
	printf("System time: %u ms\n\n\r", get_tick_persist()*TICK_TO_MS);
	
	delay_ticks(100);	//wait 1s for readability
	
	printf("Begin test cases given in module 1 document...\n\r");
	r = my_sqrt(2);
	printf("Calculated integer sq-root of 2 is %u, proper value is 1.\n\r", r);
	r = my_sqrt(4);
	printf("Calculated integer sq-root of 4 is %u, proper value is 2.\n\r", r);
	r = my_sqrt(22);
	printf("Calculated integer sq-root of 22 is %u, proper value is 4.\n\r", r);
	r = my_sqrt(121);
	printf("End requested test cases from module 1 document.\n\r");
	printf("System time: %u ms\n\n\r", get_tick_persist()*TICK_TO_MS);
	
	delay_ticks(100);	//wait 1s for readability
	
	//Test Loop
	printf("Begin test loop...\n\r");
	for (i = 0; i < 10000; i++) {
		r = my_sqrt(i);
		j += r;
	}
	printf("Sum of test loop is: %d \n\r", j);
	printf("System time: %u ms\n\n\r", get_tick_persist()*TICK_TO_MS);
	while(1){
		printf("Presss reset to re-run test bed -> (System Time: %u)\n\r", get_tick_persist()*TICK_TO_MS); //pring continue message
		delay_ticks(200);													
}
}
//EXAMPLE CODE CONFIGURATIONS (gets UART running, to digest later)
/**----------------------------------------------------------------------------
 * SystemCoreClockConfigure: configure SystemCoreClock using HSI
 *                            (HSE is not populated on Nucleo board)
 * @brief Sets up system clocks for use with UART2 output file provided by Keil. AHB = 48MHz, APB1 = 12 MHz, APB2 = 24 MHz
 * 
 * @copyright Keil uVision
 * 
 * @details This clock configuration was provided by Keil and was used to get UART2 working quickly. Sets use of HSI (16MHz), configures PLL to produce a 
 * 48 MHz signal for system clock (HCLK), sets up the APB2 to operate at 24 MHz, sets up the APB1 (UART2!!!) at 12 MHz, and sets up flash read buffers and 
 * prefetch to ensure it can keep up with the CPU clocked up at 48MHz (note these flash alterations are not needed below 24MHz [i.e. no pll]). Lots of notes
 * are below to aid in really understannding this example.
 * 
 * @note You MUST call SystemCoreClockUpdate() IMMEDIATELY after using this configuration function for it ot be accepted by the processor.
 * 
 * @author Austin Bathgate - for changes to original and comments
 * @date 9/22/2025
 */
void SystemCoreClockConfigure(void) {

  RCC->CR |= ((uint32_t)RCC_CR_HSION);                     /* Enable HSI */
  while ((RCC->CR & RCC_CR_HSIRDY) == 0);                  /* Wait for HSI Ready */

  RCC->CFGR = RCC_CFGR_SW_HSI;                             /* HSI is system clock */
  while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI);  /* Wait for HSI used as system clock */

  FLASH->ACR  = FLASH_ACR_PRFTEN;                          /* Enable Prefetch Buffer - required for flash to keep up with cpu */
  FLASH->ACR |= FLASH_ACR_ICEN;                            /* Instruction cache enable - allows storage of instructions close to cpu for faster fetch*/
  FLASH->ACR |= FLASH_ACR_DCEN;                            /* Data cache enable - allows ROM caching in RAM for faster access */
  FLASH->ACR |= FLASH_ACR_LATENCY_5WS;                     /* Flash 5 wait state - ensure flash ready for a read*/

  RCC->CFGR |= RCC_CFGR_HPRE_DIV1;                         /* HCLK = SYSCLK  - AHB (advanced high performance - core, memory, DMA, etc)- direct 48 MHz*/
  RCC->CFGR |= RCC_CFGR_PPRE1_DIV4;                        /* APB1 = HCLK/4 - the low speed peripheral bus (UART2) - 48/4 = 12MHz*/
  RCC->CFGR |= RCC_CFGR_PPRE2_DIV2;                        /* APB2 = HCLK/2  - high spoeed peripheral bus (UART 1,6) - 48-2 = 24 MHz*/

  RCC->CR &= ~RCC_CR_PLLON;                                /* Disable PLL prior to config*/

  /* PLL configuration:  VCO = HSI/M * N,  Sysclk = VCO/P */
  RCC->PLLCFGR = ( 16ul                   |                /* PLL_M =  16 - divide system clock by 16 to 1Mhz PLL in*/
                 (384ul <<  6)            |                /* PLL_N = 384 - multiply pll in by 384 to VCO, 384 MHz*/
                 (  3ul << 16)            |                /* PLL_P =   8 - divide pll out by 8 to 48 MHz*/
                 (RCC_PLLCFGR_PLLSRC_HSI) |                /* PLL_SRC = HSI - ensure source is 16 MHz internal osc */
                 (  8ul << 24)             );              /* PLL_Q =   8 - usb clock division is 8x as well, 48 MHz*/

  RCC->CR |= RCC_CR_PLLON;                                 /* Enable PLL */
  while((RCC->CR & RCC_CR_PLLRDY) == 0) __NOP();           /* Wait till PLL is ready */

  RCC->CFGR &= ~RCC_CFGR_SW;                               /* Select PLL as system clock source */
  RCC->CFGR |=  RCC_CFGR_SW_PLL;
  while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);  /* Wait till PLL is system clock src */
}
