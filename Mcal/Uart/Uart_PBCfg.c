#include "Uart_PBCfg.h"


/**
 * @brief  UART configuration sets
 * @note   This configuration sets are used to configure the UART driver
 * 
 */
const Uart_ConfigType UartConfigurationSets[] = 
{
    {
        .channel    = USART1_CHANNEL_NUMBER,
        .baudRate   = UART_BAUDRATE_115200,
        .mode       = UART_MODE_TX_RX,
        .wordLength = UART_WORD_LENGTH_8BITS,
        .stopBits   = UART_STOPBITS_1,
        .parity     = UART_PARITY_NONE,
        .OverSampling = USART_OVERSAMPLING_16,

        .TxInterruptEnable = TRUE,
        .RxInterruptEnabe  =TRUE
    }
    ,
};

//Number of uart configurations
const uint8 UartConfigNumber = sizeof(UartConfigurationSets)/sizeof(Uart_ConfigType);
