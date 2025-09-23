/**
 ******************************************************************************
 * @file           : sys_tick.c
 * @author         : Austin Bathgate
 * @version 			 : 1.1 (adapted from v1.0 which was used for PES but altered to our processor and 100ms tick)
 * @date					 : 2025-09-22
 * @brief          : Contains header for all files to initialize and use the sys_tick timer.
 * Will be configured for 100ms ticks, throwing interrupts. Using default system config of 
 * startup file and leveraging the SysTick_Config() function in the stm header.
 *
 * Loosely based on my old 50ms timer for PES but rewritten for our clock and 100ms period.
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2023 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

//INCLUDE STATEMENTS
#include "sys_tick.h"
#include <stdint.h>

static volatile uint32_t ticks;						//var for number of sys_ticks - volatile as used in isr
static volatile uint32_t ticks_persist;		//global, see header - volatile as used in isr
//FUNCTIONS
//init_sys_tick()
/**
 *  @brief   :  Initializes the sys_tick timer for 100ms if default startup file is used.
 *  Leverages SysTick_Config() for the heavy lifting
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
 */
void init_sys_tick(void){
	//Use of below statement starts sysTick, enables interrupt, and sets period using system clock by default
	SysTick_Config(SystemCoreClock / TICK_DIVISOR_10MS); 		//100ms if all startup file defaults retained
	//set vars to track ticks to 0
	__disable_irq();
	ticks = 0;
	ticks_persist = 0;
	__enable_irq();
}

//reset_tick()
/**
 *  @brief   :  Resets the system ticks to 0 and temporarily disables interrupts for race
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
 */
void reset_tick(void){
	__disable_irq();	//protect against race
	ticks = 0;			//reset ticks
	__enable_irq();		//restore interrupts
}

//fetch_tick()
/**
 *  @brief   :  Returns the current amount of 100ms system ticks as an integer.
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
 */
uint32_t fetch_tick(void){
	return ticks;
}

//fetch_tick_persist()
/**
 *  @brief   :  Returns the current amount of 100ms system ticks since startup as an integer. 
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
 */
uint32_t fetch_tick_persist(void){
	return ticks_persist;
}


//SysTick_Handler()
/**
 *  @brief   :  This interrupt handler will simply increment the system tick and ticks_persist.
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
 */
void SysTick_Handler(void){
	ticks++;
	ticks_persist++;

	//sys_tick is special and clears its own pending requests. No need to manually do so.
}


//SysTick_Delay100ms()
/**
 *  @brief   :  Delays N 100ms chunks. Should add timeout condition in future.
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
*/
void sysTick_Delay10ms(uint32_t ticks_10ms){
	reset_tick();									//set ticks to 0
	while(ticks < ticks_10ms);		//stall until delay has passed
}

