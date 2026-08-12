#ifndef _UART_PBCFG_H
#define _UART_PBCFG_H

#include "Uart_Types.h"

/*----------------------------------Define some marco for implementation--------------------------------*/

/**
 * @brief Define channel number for UART driver
 * @note  This macro is used to define the channel number for UART driver
 */
#define UART_CHANNEL_NUMBER    6U

#define USART1_CHANNEL_NUMBER  0U
#define USART2_CHANNEL_NUMBER  1U
#define USART3_CHANNEL_NUMBER  2U
#define UART4_CHANNEL_NUMBER   3U
#define UART5_CHANNEL_NUMBER   4U
#define USART6_CHANNEL_NUMBER  5U

/**
 * @brief Define Uart Baudrate Type
 */
#define UART_BAUDRATE_9600     9600U
#define UART_BAUDRATE_19200    19200U
#define UART_BAUDRATE_38400    38400U
#define UART_BAUDRATE_57600    57600U
#define UART_BAUDRATE_115200   115200U
#define UART_BAUDRATE_230400   230400U
#define UART_BAUDRATE_460800   460800U


extern const Uart_ConfigType UartConfigurationSets[];
extern const uint8 UartConfigNumber;

#endif