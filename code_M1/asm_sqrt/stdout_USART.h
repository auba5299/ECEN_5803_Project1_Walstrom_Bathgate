/**-----------------------------------------------------------------------------
 * @file  		stdout_USART.c
 * @brief 		STDOUT USART Template
 * @version   1.0.0
 * @brief 		My header for the standard USART template from Keil used for example UART2 setup.
 * To be analyzed fully in future before	we begin a UART module in classs but I understand the basics. 
 * @details   Simply sets up UART2 for 115200-8-N-1 operation and redefines the 
 * system putchar function (In tendem with ARM compiler file retarget_io.c (Copyright ARM 2013-2025)) provided with compiler
 * set to user mode. Note that output is handled here, but input is not yet remapped or used on UART2.  
 * @note 			For this to work, you must in "Manage Run Time Environment" -> "Compiler" -> "I/O" -> "STDOUT" ensure the checkbox is selected
 * and the dropdown is set to "User". 
 * @author    Austin Bathgate - for modifications, headers, and comments
 * @date 			9/22/2025
 *-----------------------------------------------------------------------------*/


/**
*
*	@brief			Initializes UART2 at 115200-8-N-1
* @return     0 on success, or -1 on error.
* @copyright Keil uVision and ARM
*/
int stdout_init (void);

/**
  @brief 						Put a character to the stdout, remapped to UART2

  @params   				ch  Character to output
  @return     The character written, or -1 on write error.
*/
int stdout_putchar (int ch);