#include "Uart_Irq.h"

extern Uart_ContextType Uart_ContextTable[UART_CHANNEL_NUMBER];
extern Uart_DriverStatusType UartDriverStatus[UART_CHANNEL_NUMBER];

static void Usart_IrqHandler(UART_Reg_TypeDef_t* Instance, Uart_ChannelType Channel)
{
    /*Received Data Ready to be Read - RXNE = 1*/
    if((Instance->CR1 & USART_CR1_RXNEIE) && (Instance->SR & USART_SR_RXNE))
    {
        uint8* RxBuffer = Uart_ContextTable[Channel].RxBuffer;
        
        RxBuffer[Uart_ContextTable[Channel].RxIndex++] = (uint8)Instance->DR;

        if(Uart_ContextTable[Channel].RxLength == Uart_ContextTable[Channel].RxIndex)
        {
            //Disable RXNEIE
            Instance->CR1 &= ~USART_CR1_RXNEIE;
            //Recover Driver Status
            if(UartDriverStatus[Channel] == UART_DRIVER_BUSY_RX)
            {
                UartDriverStatus[Channel] = UART_DRIVER_READY;
            }
            else if(UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX_RX)
            {
                UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX;
            }
            //Reset context
            Uart_ContextTable[Channel].RxBuffer = NULL_PTR;
            Uart_ContextTable[Channel].RxLength = 0;
            Uart_ContextTable[Channel].RxIndex = 0;
            //Callback
            if(Uart_ContextTable[Channel].Uart_RxCompleteCallback != NULL_PTR)
            {
                Uart_ContextTable[Channel].Uart_RxCompleteCallback();
            }
        }
    }

    /*Transmission Complete*/
    if((Instance->CR1 & USART_CR1_TCIE) && (Instance->SR & USART_SR_TC)) 
    {
        //Clear TC
        Instance->SR &= ~USART_SR_TC;
        //Disable TC interrupt
        Instance->CR1 &= ~USART_CR1_TCIE;
        //Driver status
        /**
         * TX_Busy->Ready
         * TX_Rx_Busy->RxBusy
         */
        if(UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX)
        {
            UartDriverStatus[Channel] = UART_DRIVER_READY;
        }
        else if(UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX_RX)
        {
            UartDriverStatus[Channel] = UART_DRIVER_BUSY_RX;
        }
        //Reset Context
        Uart_ContextTable[Channel].TxIndex = 0;
        Uart_ContextTable[Channel].TxBuffer = NULL_PTR;
        Uart_ContextTable[Channel].TxLength = 0;
        //Callback
        if(Uart_ContextTable[Channel].Uart_TxCompleteCallback != NULL_PTR)
        {
            Uart_ContextTable[Channel].Uart_TxCompleteCallback();
        }
    }

    /*Transmit Data Register Empty: TXE = 1*/
    if((Instance->CR1 & USART_CR1_TXEIE) && (Instance->SR & USART_SR_TXE))
    {
        uint8* TxBuffer = Uart_ContextTable[Channel].TxBuffer;
        uint16 TxIndex  = Uart_ContextTable[Channel].TxIndex;
        uint16 TxLength = Uart_ContextTable[Channel].TxLength;
        
        if(TxLength > TxIndex)
        {
            //Update Index in Uart_ContextTable and write data to DR
            Instance->DR = TxBuffer[Uart_ContextTable[Channel].TxIndex++];
        }
        else if(TxLength == TxIndex)
        {
            Instance->CR1 &= ~USART_CR1_TXEIE;
            Instance->CR1 |= USART_CR1_TCIE;
        }
    }
}

void USART1_IRQHandler(void)
{
    Usart_IrqHandler(USART1,USART1_CHANNEL_NUMBER);
}




