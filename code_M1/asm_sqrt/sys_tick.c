/**
 ******************************************************************************
 * @file     	sys_tick.c
 * @author    Austin Bathgate
 * @version 	1.1 (adapted from v1.0 which was used for PES but altered to our processor and 100ms tick)
 * @date			2025-09-22
 * @brief     Contains all files to initialize and use the sys_tick timer. Leberages SysTick_Config() and SystemCoreClock
 *            function and variable to allow for easy portability across different processor speeds and osc configs. 
 * @note			See header file for more on setting and adjusting period. 
 *            
 *
 * References Loosly based on my old PES sysTick code but adapted to be highy generic and portable.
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

//FILE SCOPE VARIABLES - PRIVATE!
static volatile uint32_t ticks;						//var for number of sys_ticks - volatile as used in isr
static volatile uint32_t ticks_persist;		//global, see header - volatile as used in isr

//FUNCTIONS
//init_10ms_sys_tick()
void init_10ms_sys_tick(void){
	//Use of below statement starts sysTick, enables interrupt, and sets period using system clock by default
	SysTick_Config(SystemCoreClock / TICK_DIVISOR); 		//100ms if all startup file defaults retained
	__disable_irq();  //set vars to track ticks to 0 and handle race
	ticks = 0;
	ticks_persist = 0;
	__enable_irq();
}

//reset_tick()
void reset_tick(void){
	__disable_irq();	//protect against race
	ticks = 0;				//reset ticks
	__enable_irq();		//restore interrupts
}

//get_tick()
uint32_t get_tick(void){
	return ticks;
}

//get_tick_persist()
uint32_t get_tick_persist(void){
	return ticks_persist;
}


//SysTick_Handler()
void SysTick_Handler(void){
	ticks++;
	ticks_persist++;
	//sys_tick is special and clears its own pending requests. No need to manually do so.
}

//SysTick_Delay100ms()
void delay_ticks(uint32_t ticks_10ms){
	reset_tick();									//set ticks to 0
	while(ticks < ticks_10ms);		//stall until delay has passed
}

