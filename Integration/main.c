#include "Port.h"
#include "Mcu.h"
#include "Dio.h"
#include "Can.h"
#include "FreeRTOS.h"
#include "stm32f407xxx_rcc.h"
#include "ScheM_Can.h"
#include "Uart.h"
#include "Gpt.h"

#include "task.h"

extern void (*Gpt_CallbackFunction[GPT_CHANNEL_NUMBER])(void);

uint8 RxBuffer[1024];

void TxCallback(void)
{
    Uart_WriteMessagePolling(USART1_CHANNEL_NUMBER,(uint8*)"Hello from callback Tx Complete Callback\r\n",
                            sizeof("Hello from callback Tx Complete Callback\r\n") - 1U);
}

void UartRxCallback(void)
{
    Uart_WriteMessagePolling(USART1_CHANNEL_NUMBER,(uint8*)"Hello from callback Rx Complete Callback\r\n",
                            sizeof("Hello from callback Rx Complete Callback\r\n") - 1U);
    Uart_WriteMessagePolling(USART1_CHANNEL_NUMBER,RxBuffer,20);
    Uart_WriteMessagePolling(USART1_CHANNEL_NUMBER,(uint8*)"\r\n",2);                
}

void BlinkLed(void)
{
    static uint32 count = 0;
    Dio_FlipChannel(DIO_CHANNEL_ID(DIO_PORT_A,DIO_CHANNEL_7));
    Uart_ReadInterrupt(USART1_CHANNEL_NUMBER,RxBuffer,20);  
    if(count % 10 == 0)
    {
        Uart_WriteInterrupt(USART1_CHANNEL_NUMBER,(uint8*)"Test tx callback uart\r\n",
                                            sizeof("Test tx callback uart\r\n") - 1);
    }
    
    count++;

}

static uint8 TxData[8] =
{
    0x11,
    0x22,
    0x33,
    0x44,
    0x55,
    0x66,
    0x77,
    0x88
};

static const Can_PduType TestPdu =
{
    .id          = 0x123,
    .length      = 8,
    .sdu         = TxData,
    .swPduHandle = 0
};


static void LedTask(void *pvParameters)
{
    (void)pvParameters;

    while (1)
    {
        // Uart_WriteMessagePolling(USART1_CHANNEL_NUMBER,
        //                         (uint8*)"Nguyen Minh Tuan - 2115179 \r\n",
        //                         sizeof("Nguyen Minh Tuan - 2115179 \r\n") - 1U);

        // Uart_ReadMessagePolling(USART1_CHANNEL_NUMBER,RxBuffer,20);

        Uart_WriteMessagePolling(USART1_CHANNEL_NUMBER,(uint8*)"AT+CPIN?\r",10);
        Dio_FlipChannel(DIO_CHANNEL_ID(DIO_PORT_A,DIO_CHANNEL_6));
        
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void CanTransmitTask(void *pvParameters)
{
    (void)pvParameters;

    

    while(1)
    {
        Std_ReturnType ret;
        

        

        if(ret == E_OK)
        {
            Dio_FlipChannel(DIO_CHANNEL_ID(DIO_PORT_A,
                                           DIO_CHANNEL_7));
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void Can_MainFunctionTask(void *pvParameters)
{
    while(1)
    {
        Can_MainFunction_Write();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
    

int main(void)
{
    /* Initialize the MCU */
    
    Mcu_Init(&Mcu_ConfigTable);
    Mcu_InitClock(MCU_CLOCK_168MHZ); /* Select clock setting 0 from the configuration table */
    Mcu_DistributePllClock();
    /* Initialize the Port driver with the configuration structure */
    Port_Init(&Port_ConfigTable);
    /* Initialize the SysTick timer */

    //Can_Init(Can_ConfigSets);
    Uart_Init();
    Gpt_Init(&GptDriverConfigSet);

    // 
    Gpt_EnableNotification(GPT_CHANNEL_0);
    Gpt_StartTimer(GPT_CHANNEL_0,Gpt_MsToTicks(GPT_CHANNEL_0,500));
    Gpt_CallbackFunction[GPT_CHANNEL_0] = BlinkLed;
    Uart_ReadInterrupt(USART1_CHANNEL_NUMBER,RxBuffer,20);
    Uart_WriteInterrupt(USART1_CHANNEL_NUMBER,(uint8*)"Test tx callback uart\r\n",sizeof("Test tx callback uart\r\n") - 1);
    Uart_RegisterRxCompleteCallback(USART1_CHANNEL_NUMBER,UartRxCallback);
    Uart_RegisterTxCompleteCallback(USART1_CHANNEL_NUMBER,TxCallback);
    while(1)
    {
        
        
        
    }

    return 0;
}
