#ifndef _UART_TYPES_H_
#define _UART_TYPES_H_

#include "stm32f407xxx_uart.h"

/**
 * Type definition for UART channel
 */
typedef uint8 Uart_ChannelType;

/**
 * Type definition for UART baud rate
 */
typedef uint32 Uart_BaudRateType;

/**
 * Type definition for UART word length
 */
typedef enum
{
    UART_WORD_LENGTH_8BITS = 0U,
    UART_WORD_LENGTH_9BITS = 1U
} Uart_WordLengthType;

/**
 * Type definition for UART parity
 */
typedef enum
{
    UART_PARITY_NONE = 0U,
    UART_PARITY_ODD = 1U,
    UART_PARITY_EVEN = 2U
} Uart_ParityType;

/**
 * type definition for UART stop bits
 */
typedef enum
{
    UART_STOPBITS_1 = 0U,
    UART_STOPBITS_0_5 = 1U,
    UART_STOPBITS_2 = 2U,
    UART_STOPBITS_1_5 = 3U
} Uart_StopBitsType;

/**
 * type definition for UART mode
 */
typedef enum
{
    UART_MODE_TX = 0U,
    UART_MODE_RX = 1U,
    UART_MODE_TX_RX = 2U
} Uart_ModeType;

/**
 * type definition for sampling bits
 */
typedef enum
{
    UART_OVERSAMPLING_BY_16 = 0U,
    UART_OVERSAMPLING_BY_8  = 1U
} Uart_OverSamplingType;

/**
 * Driver status type for UART driver
 */
typedef enum
{
    UART_DRIVER_UNINIT = 0,   
    UART_DRIVER_READY,        
    UART_DRIVER_BUSY_TX,     
    UART_DRIVER_BUSY_RX,      
    UART_DRIVER_BUSY_TX_RX,  
    UART_DRIVER_ERROR        
} Uart_DriverStatusType;

/**
 * @brief Structure for UART configuration
 * This structure holds the configuration parameters for a UART channel.
 */
typedef struct
{
    Uart_ChannelType channel;
    Uart_BaudRateType baudRate;
    Uart_WordLengthType wordLength;
    Uart_ParityType parity;
    Uart_StopBitsType stopBits;
    Uart_OverSamplingType OverSampling;
    Uart_ModeType mode;

    boolean TxInterruptEnable;
    boolean RxInterruptEnabe;
} Uart_ConfigType;

/**
 * @brief Structure for UART Context
 * 
 */
typedef struct
{
    uint8 *TxBuffer;
    uint16 TxIndex;
    uint16 TxLength;
    void (*Uart_TxCompleteCallback)(void);

    uint8 *RxBuffer;
    uint16 RxIndex;
    uint16 RxLength;
    void (*Uart_RxCompleteCallback)(void);

    Uart_DriverStatusType PreviousDriverStatus;
} Uart_ContextType;


#endif /* _UART_TYPES_H_ */