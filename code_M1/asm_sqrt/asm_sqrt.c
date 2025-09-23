/*----------------------------------------------------------------------------
 * Name:    asm_sqrt.c
 * Purpose: test square root assembly function
 *----------------------------------------------------------------------------
 * This file is part of the uVision/ARM development tools.
 * This software may only be used under the terms of a valid, current,
 * end user licence from KEIL for a compatible version of KEIL software
 * development tools. Nothing else gives you the right to use this software.
 *
 * This software is supplied "AS IS" without warranties of any kind.
 *
 * Copyright (c) 2015 Keil - An ARM Company. All rights reserved.
 *----------------------------------------------------------------------------*/


//LIBRARY INCLUDES
#include <stdio.h>				//For standard I/O				
#include <stdint.h>				//For specific typedefs

#include "sys_tick.h"
#include "stm32f4xx.h"   // Device header - for remapping print output

//FILE / FUNCTION INCLUDES
//		see my_sqrt.s
extern uint32_t my_sqrt(uint32_t x);		//square root function from square root assembly file (my_sqrt.s)
extern int stdout_init (void);					//link to c file containing function, just using from example but will place in header appropriately later
void SystemCoreClockConfigure(void);		//necessary to oget UART2 print statements to run

int main (void) {
	//INITIALIZATIONS - system inits in startup file, clocks as below for example printf()
	SystemCoreClockConfigure();		//configure clocks as used in example project
	SystemCoreClockUpdate();			//must call to update clock from new values in these registers
	stdout_init();								//setup UART2 using Keil example function
	init_sys_tick();							//84MHz clock, 84E3 ticks, 1ms tick, begin clock, interrupt on
	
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
	printf("System time: %u ms\n\n\r", fetch_tick_persist()*TICK_TO_MS);
	
	sysTick_Delay10ms(100);	//wait 1s for readability
	
	printf("Begin test cases given in module 1 document...\n\r");
	r = my_sqrt(2);
	printf("Calculated integer sq-root of 2 is %u, proper value is 1.\n\r", r);
	r = my_sqrt(4);
	printf("Calculated integer sq-root of 4 is %u, proper value is 2.\n\r", r);
	r = my_sqrt(22);
	printf("Calculated integer sq-root of 22 is %u, proper value is 4.\n\r", r);
	r = my_sqrt(121);
	printf("End requested test cases from module 1 document.\n\r");
	printf("System time: %u ms\n\n\r", fetch_tick_persist()*TICK_TO_MS);
	
	sysTick_Delay10ms(100);	//wait 1s for readability
	
	//Test Loop
	printf("Begin test loop...\n\r");
	for (i = 0; i < 10000; i++) {
		r = my_sqrt(i);
		j += r;
	}
	printf("Sum of test loop is: %d \n\r", j);
	printf("System time: %u ms\n\n\r", fetch_tick_persist()*TICK_TO_MS);
	
	printf("Presss reset to re-run test bed ->\n\r");
}

//EXAMPLE CODE CONFIGURATIONS (gets UART running, to digest later)
/*----------------------------------------------------------------------------
 * SystemCoreClockConfigure: configure SystemCoreClock using HSI
                             (HSE is not populated on Nucleo board)
 *----------------------------------------------------------------------------*/
void SystemCoreClockConfigure(void) {

  RCC->CR |= ((uint32_t)RCC_CR_HSION);                     /* Enable HSI */
  while ((RCC->CR & RCC_CR_HSIRDY) == 0);                  /* Wait for HSI Ready */

  RCC->CFGR = RCC_CFGR_SW_HSI;                             /* HSI is system clock */
  while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_HSI);  /* Wait for HSI used as system clock */

  FLASH->ACR  = FLASH_ACR_PRFTEN;                          /* Enable Prefetch Buffer */
  FLASH->ACR |= FLASH_ACR_ICEN;                            /* Instruction cache enable */
  FLASH->ACR |= FLASH_ACR_DCEN;                            /* Data cache enable */
  FLASH->ACR |= FLASH_ACR_LATENCY_5WS;                     /* Flash 5 wait state */

  RCC->CFGR |= RCC_CFGR_HPRE_DIV1;                         /* HCLK = SYSCLK */
  RCC->CFGR |= RCC_CFGR_PPRE1_DIV4;                        /* APB1 = HCLK/4 */
  RCC->CFGR |= RCC_CFGR_PPRE2_DIV2;                        /* APB2 = HCLK/2 */

  RCC->CR &= ~RCC_CR_PLLON;                                /* Disable PLL */

  /* PLL configuration:  VCO = HSI/M * N,  Sysclk = VCO/P */
  RCC->PLLCFGR = ( 16ul                   |                /* PLL_M =  16 */
                 (384ul <<  6)            |                /* PLL_N = 384 */
                 (  3ul << 16)            |                /* PLL_P =   8 */
                 (RCC_PLLCFGR_PLLSRC_HSI) |                /* PLL_SRC = HSI */
                 (  8ul << 24)             );              /* PLL_Q =   8 */

  RCC->CR |= RCC_CR_PLLON;                                 /* Enable PLL */
  while((RCC->CR & RCC_CR_PLLRDY) == 0) __NOP();           /* Wait till PLL is ready */

  RCC->CFGR &= ~RCC_CFGR_SW;                               /* Select PLL as system clock source */
  RCC->CFGR |=  RCC_CFGR_SW_PLL;
  while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);  /* Wait till PLL is system clock src */
}
