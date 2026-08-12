#ifndef __UART_H__
#define __UART_H__

#include "Uart_PBCfg.h"

#define UART_CHANNEL_NUMBER     6U


Std_ReturnType Uart_Init(void);
Uart_DriverStatusType Uart_GetDriverStatus(Uart_ChannelType Channel);

Std_ReturnType Uart_WriteBytePolling(Uart_ChannelType Channel ,uint8 Data);
Std_ReturnType Uart_WriteMessagePolling(Uart_ChannelType Channel ,uint8* pData ,uint16 Length);
Std_ReturnType Uart_ReadBytePolling(Uart_ChannelType Channel, uint8* pData);
Std_ReturnType Uart_ReadMessagePolling(Uart_ChannelType Channel, uint8* pData, uint16 Length);

Std_ReturnType Uart_WriteInterrupt(Uart_ChannelType Channel ,uint8* pData , uint16 Length);

Std_ReturnType Uart_ReadInterrupt(Uart_ChannelType Channel, uint8* pData, uint16 Length);


/*API Extension*/
Std_ReturnType Uart_RegisterRxCompleteCallback(Uart_ChannelType Channel, void* pvFunction);
Std_ReturnType Uart_RegisterTxCompleteCallback(Uart_ChannelType Channel, void* pvFunction);

#endif /*__UART_H__*/
