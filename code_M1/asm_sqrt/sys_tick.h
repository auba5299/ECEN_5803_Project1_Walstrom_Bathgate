/**
 ******************************************************************************
 * @file          	sys_tick.h
 * @author          Austin Bathgate
 * @version 			  1.1 (adapted from v1.0 which was used for PES but altered to be more generic)
 * @date					  2025-09-22
 * @brief           Contains header for all files to initialize and use the sys_tick timer.
 * 
 * @details Header file allows public access to functions but not tick veriables. The tick period is set in the initialization
 *          and references the systemCoreClock to allow for use between different oscillator setups. It contains a resettable 
 *          tick variable useful for delays and timing function calls when a small tick is used. Interrupt based and contains handler
 *          to increment the resettable (ticks) and non-resettable (ticks_persist) tick variables.
 * @note    To set the tick period, all one must do is change the macros at the start of this header. make sure to change both together
 *          to ensure proper function. Recall by using the system clock, this sets a 1Hz period and the divisor variable 
 *          is used to reduce 1Hz by the factor desired. 
 * 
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

#ifndef SYS_TICK_H_
#define SYS_TICK_H_
//CONSTANTS AND MACROS
#define TICK_DIVISOR 100				//base period is 1s, divide by this to set tick period. Current: 10ms from 1s/100
#define TICK_TO_MS 10						//must align with above (Current 10 for 10ms)
//INCLUDE STATEMENTS
#include "stm32f4xx.h"   // Device header - for access to sysTick functions
//FUNCTIONS
//init_10ms_sys_tick()
/**
 *  @brief		Initializes the sys_tick timer for 10ms ticks. Based on sysCoreClock and will accomidate whichever clock is used.
 *            Uses system configuration which enables interrupt and begins the clock. Although no direct returns 2 
 *            counter variables are setup, ticks for a resettable counter and ticks_persist which is non-resettable and 
 *            will max out at ~497 days.
 *  
 *  @note     Initializes tick time tracking variables, private to file and only accessable through this API.
 *  @param  	None
 *  @returns 	None
 *  @author   Austin Bathgate
 */
void init_10ms_sys_tick(void);


//reset_tick()
/**
 *  @brief    Resets the system ticks to 0 and temporarily disables interrupts for race. This will reset ticks 
 *            but not the persistent system ticks which are non-resettable.
 *  @param    None
 *  @returns  None
 *  @author   Austin Bathgate
 */
void reset_tick(void);


//get_tick()
/**
 *  @brief    Returns the current amount of resettable system ticks as an integer. 
 *  @note			System tick duration is set by the initialization function used, time left generic here so please
 *            include a note in main file using of tick size.
 *  @param    None
 *  @returns  uint32_t ticks: number of resettable ticks since last reset_tick() call
 *  @author   Austin Bathgate
 */
uint32_t get_tick(void);


//get_tick_persist()
/**
 *  @brief    Returns the current amount of non-resettable system ticks since startup as an unsigned integer. 
 *  @note			System tick duration is set by the initialization function used, time left generic here so please
 *            include a note in main file using of tick size.
 *  @param    None
 *  @returns  uint32_t ticks_persist: number of persistent ticks since startup
 *  @author   Austin Bathgate
 */
uint32_t get_tick_persist(void);


//SysTick_Handler()
/**
 *  @brief    This interrupt handler will simply increment the ticks and ticks_persist variables at the cycle / period
 *            defined in the initialization.
 *  @param    None
 *  @returns  None
 *  @author   Austin Bathgate
 */
void SysTick_Handler(void);


//SysTick_Delay100ms()
/**
 *  @brief    Delays N 10ms chunks. Should add timeout condition in future.
 *  @param    None
 *  @returns  None
 *  @author 	Austin Bathgate
*/
void delay_ticks(uint32_t ticks_10ms);

#endif /* SYS_TICK_H_ */
