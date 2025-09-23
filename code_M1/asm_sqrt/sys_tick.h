/**
 ******************************************************************************
 * @file           : sys_tick.h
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

#ifndef SYS_TICK_H_
#define SYS_TICK_H_
//CONSTANTS AND MACROS
#define TICK_DIVISOR_10MS 100											//division of system clock by 10 for nuumber of ticks = 100ms with default config
#define TICK_TO_MS 10
//INCLUDE STATEMENTS
#include "stm32f4xx.h"   // Device header - for access to sysTick functions
//FUNCTIONS
//init_sys_tick()
/**
 *  @brief   :  Initializes the sys_tick timer for 100ms if default startup file is used.
 *  Leverages SysTick_Config() for the heavy lifting
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
 */
void init_sys_tick(void);

//reset_tick()
/**
 *  @brief   :  Resets the system ticks to 0 and temporarily disables interrupts for race
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
 */
void reset_tick(void);

//fetch_tick()
/**
 *  @brief   :  Returns the current amount of 100ms system ticks as an integer. 
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
 */
uint32_t fetch_tick(void);

//fetch_tick_persist()
/**
 *  @brief   :  Returns the current amount of 100ms system ticks since startup as an integer. 
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
 */
uint32_t fetch_tick_persist(void);

//SysTick_Handler()
/**
 *  @brief   :  This interrupt handler will simply increment the system tick and ticks_persist.
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
 */
void SysTick_Handler(void);

//SysTick_Delay100ms()
/**
 *  @brief   :  Delays N 10ms chunks. Should add timeout condition in future.
 *  @params  :  None
 *  @returns :  None
 *  @author  :  Austin Bathgate
*/
void sysTick_Delay10ms(uint32_t ticks_10ms);

#endif /* SYS_TICK_H_ */
