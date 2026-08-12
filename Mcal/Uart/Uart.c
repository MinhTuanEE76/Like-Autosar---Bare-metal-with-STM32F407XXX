#include "Uart.h"
#include "Mcu.h"
#include "stm32f407xxx_rcc.h"
#include "nvic.h"

//UartConfiguration: pointer to address contain fixed parameters
static const Uart_ConfigType* UartConfigurationPtr = NULL_PTR;
//UartDriverstatus: save driver status each channel 
Uart_DriverStatusType UartDriverStatus[UART_CHANNEL_NUMBER] = {UART_DRIVER_UNINIT};
//Uart_ContextTable: save context each channel: driver status, txbuffer, rxbuffer, length
Uart_ContextType Uart_ContextTable[UART_CHANNEL_NUMBER];
//UsartTabe: save pointer that point to USART Instance
UART_Reg_TypeDef_t* UsartTable[] =
{
    USART1, 
    USART2,
    USART3,
    UART4,
    UART5,
    USART6
} ;
 
//UsartIrq : save corresponding Irq Identifier to enable NVIC
IRQn_Type UsartIrq[UART_CHANNEL_NUMBER] = 
{
    USART1_IRQn,
    USART2_IRQn,
    USART3_IRQn,
    UART4_IRQn,
    UART5_IRQn,
    USART6_IRQn
};

/**
 * @brief Uart_lEnableClock
 * @param UartChannelId
 */

static inline void Uart_lEnableClock(Uart_ChannelType UartChannelId)
{
    switch(UartChannelId)
    {
        case USART1_CHANNEL_NUMBER:
            RCC_ENABLE_USART1_CLK();
            break;
        
        case USART2_CHANNEL_NUMBER:
            RCC_ENABLE_USART2_CLK();
            break;
        
        case USART3_CHANNEL_NUMBER:
            RCC_ENABLE_USART3_CLK();
            break;

        case UART4_CHANNEL_NUMBER:
            RCC_ENABLE_UART4_CLK(); 
            break;

        case UART5_CHANNEL_NUMBER:
            RCC_ENABLE_UART5_CLK();
            break;

        case USART6_CHANNEL_NUMBER:
            RCC_ENABLE_USART6_CLK();
            break;
    }
}

/**
 * @brief Uart_lCalculateBaudRate_Apb1 and Uart_lCalculateBaudRate_Apb2
 */

static inline void Uart_lCalculateBaudRate_Apb1(Uart_BaudRateType BaudRate,
                                                UART_Reg_TypeDef_t *Instance)
{
    uint32 Fclk = Mcu_GetPclk1Freq();

    uint32 UsartDiv;
    uint32 Mantissa;
    uint32 Fraction;

    if (Instance->CR1 & USART_CR1_OVER8)
    {
        /*-----------------------------------------
         * Oversampling by 8
         *
         * USARTDIV = Fclk / (8 × Baud)
         *----------------------------------------*/

        UsartDiv = ((Fclk * 2U) + (BaudRate / 2U)) / BaudRate;

        Mantissa = UsartDiv >> 4U;

        Fraction = (UsartDiv & 0x0FU) >> 1U;

        Instance->BRR =(uint32)((Mantissa << 4U) | (Fraction & 0x07U));
    }
    else
    {
        /*-----------------------------------------
         * Oversampling by 16
         *
         * USARTDIV = Fclk / (16 × Baud)
         *----------------------------------------*/

        UsartDiv = (Fclk + (BaudRate / 2U)) / BaudRate;

        Mantissa = UsartDiv >> 4U;

        Fraction = UsartDiv & 0x0FU;

        Instance->BRR = (uint32)((Mantissa << 4U) | (Fraction & 0x0FU));
    }
}

static inline void Uart_lCalculateBaudRate_Apb2(Uart_BaudRateType BaudRate,
                                                UART_Reg_TypeDef_t *Instance)
{
    uint32 Fclk = Mcu_GetPclk2Freq();

    uint32 UsartDiv;
    uint32 Mantissa;
    uint32 Fraction;

     if (Instance->CR1 & USART_CR1_OVER8)
    {
        /*-----------------------------------------
         * Oversampling by 8
         *
         * USARTDIV = Fclk / (8 × Baud)
         *----------------------------------------*/

        UsartDiv = ((Fclk * 2U) + (BaudRate / 2U)) / BaudRate;

        Mantissa = UsartDiv >> 4U;

        Fraction = (UsartDiv & 0x0FU) >> 1U;

        Instance->BRR =(uint32)((Mantissa << 4U) | (Fraction & 0x07U));
    }
    else
    {
        /*-----------------------------------------
         * Oversampling by 16
         *
         * USARTDIV = Fclk / (16 × Baud)
         *----------------------------------------*/

        UsartDiv = (Fclk + (BaudRate / 2U)) / BaudRate;

        Mantissa = UsartDiv >> 4U;

        Fraction = UsartDiv & 0x0FU;

        Instance->BRR = (uint32)((Mantissa << 4U) | (Fraction & 0x0FU));
    }
}

/**
 * @brief Set Baurate
 * @name Uart_lSetBaudrate
 * 
 */
static inline void Uart_lSetBaudRate(Uart_BaudRateType BaudRate, Uart_ChannelType ChannelId)
{
    UART_Reg_TypeDef_t* Instance = UsartTable[ChannelId];

    //USART1 and USART6 belong to APB2 bus
    if(ChannelId == USART1_CHANNEL_NUMBER || ChannelId == USART6_CHANNEL_NUMBER)
    {
        Uart_lCalculateBaudRate_Apb2(BaudRate, Instance);
    }
    else //others USART using APB1 Bus
    {
        Uart_lCalculateBaudRate_Apb1(BaudRate, Instance);
    }
}

/**
 * 
 */
static inline void Uart_lSetOpreationMode(Uart_ModeType Mode, UART_Reg_TypeDef_t* Instance)
{
    //clear bits TE, RE
    Instance->CR1 &= ~(USART_CR1_TE | USART_CR1_RE);

    switch(Mode)
    {
        case UART_MODE_TX:
            Instance->CR1 |= USART_CR1_TE;
            break;

        case UART_MODE_RX:
            Instance->CR1 |= USART_CR1_RE;
            break;

        case UART_MODE_TX_RX:
            Instance->CR1 |= USART_CR1_TE;
            Instance->CR1 |= USART_CR1_RE;
            break;

        default:
            break;
    }
}

/**
 * @brief Uart_lInitHardware
 * @note This function configure parameters by manipulating registers directly
 * @note using UartConfigurationPtr to configure
 */
static inline Std_ReturnType Uart_lInitHardware(const Uart_ConfigType* UartCfg)
{
    if(UartCfg == NULL_PTR)
    {
        return E_NOT_OK;
    }

    
    UART_Reg_TypeDef_t* Instance = UsartTable[UartCfg->channel];

    //Enable Clock corresponding USRT
    Uart_lEnableClock(UartCfg->channel);

    //Disable UART
    Instance->CR1 &= ~USART_CR1_UE;

    /**
     * Configure frame format:
     * + Word Length
     * + Parity
     * + Stop bits
     */
    Instance->CR1 &= ~(USART_CR1_M | USART_CR1_PS);
    Instance->CR2 &= ~(USART_CR2_STOP);

    Instance->CR1 |= (UartCfg->wordLength << USART_CR1_M_Pos);
    Instance->CR1 |= (UartCfg->parity << USART_CR1_PS_Pos);
    Instance->CR2 |= (UartCfg->stopBits << USART_CR2_STOP_Pos);

    //Configure Oversampling
    Instance->CR1 &= ~(USART_CR1_OVER8);
    Instance->CR1 |= (UartCfg->OverSampling << USART_CR1_OVER8_Pos);

    //Configure baudrate
    Uart_lSetBaudRate(UartCfg->baudRate, UartCfg->channel);

    //Hardware Flow control

    //Configure Mode
    Uart_lSetOpreationMode(UartCfg->mode, Instance);
    //Configure Interrupt
    Nvic_EnableIRQ(UsartIrq[UartCfg->channel]);

    //Enable UART 
    Instance->CR1 |= USART_CR1_UE;

    return E_OK;
}

/**
 * @brief Initialization USART
*/
Std_ReturnType Uart_Init(void)
{
    for(uint8 i = 0 ; i < UART_CHANNEL_NUMBER ; i++)
    {
        if(UartDriverStatus[i] != UART_DRIVER_UNINIT)
        {
            return E_NOT_OK;
        }
    }
    
    UartConfigurationPtr = UartConfigurationSets;

    for(uint8 i = 0 ; i < UartConfigNumber ; i++)
    {
        if(Uart_lInitHardware(&UartConfigurationPtr[i]) != E_OK)
        {
            return E_NOT_OK;
        }
        UartDriverStatus[i] = UART_DRIVER_READY;
    }

    
    return E_OK;
}

/**
 * @brief Get Driver Status
 * @param Channel
 */
Uart_DriverStatusType Uart_GetDriverStatus(Uart_ChannelType Channel)
{
    return UartDriverStatus[Channel];
}

/**
 * @brief Transmit a single byte - POLLING
 * @param Channel Identifer of USART
 * @param Data tranfer data
 */
Std_ReturnType Uart_WriteBytePolling(Uart_ChannelType Channel ,uint8 Data)
{
    //Check status UartWrite is available when READY and RX_BUSY
    if(UartDriverStatus[Channel] == UART_DRIVER_UNINIT || UartDriverStatus[Channel] == UART_DRIVER_ERROR 
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX_RX)
    {
        return E_NOT_OK;
    }

    //Update Driver Status
    if(UartDriverStatus[Channel] == UART_DRIVER_READY)
    {
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX;
    }
    else
    {
        //At here Driver Status is in UART_DRIVER_BUSY_RX
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX_RX;
    }

    UART_Reg_TypeDef_t* Instance = UsartTable[Channel];

    while(!(Instance->SR & USART_SR_TXE))
    {
        //Timeout
    }

    Instance->DR = Data;

    //Return Driver Status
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

    return E_OK;
}

/**
 * @brief Transmit message which have many bytes
 * @param Channel
 * @param pData : pointer to data
 * @param Length : length of data will be transmitted
 */
Std_ReturnType Uart_WriteMessagePolling(Uart_ChannelType Channel ,uint8* pData ,uint16 Length)
{   
   //Check status UartWrite is available when RX is operating
    if(UartDriverStatus[Channel] == UART_DRIVER_UNINIT || UartDriverStatus[Channel] == UART_DRIVER_ERROR 
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX_RX)
    {
        return E_NOT_OK;
    }
    //Validate parameters
    if(pData == NULL_PTR || Length == 0 )
    {
        return E_NOT_OK;
    }

    if(Length == 1U)
    {
        return Uart_WriteBytePolling(Channel,*pData);
    }

    //Update Driver Status
    if(UartDriverStatus[Channel] == UART_DRIVER_READY)
    {
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX;
    }
    else
    {
        //At here Driver Status is in UART_DRIVER_BUSY_RX
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX_RX;
    }

    UART_Reg_TypeDef_t* Instance = UsartTable[Channel];

    for(uint16 i = 0 ; i < Length ; i ++)
    {
        while(!(Instance->SR & USART_SR_TXE))
        {
            //Timeout
        }
        Instance->DR = pData[i];

        if(i == Length - 1U)
        {
            while(!(Instance->SR & USART_SR_TC))
            {
                //timeout
            }
        }
    }
    
    //Return Driver Status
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
    return E_OK;
}

/**
 * @brief Read a single byte - POLLING
 * @param Channel Identifer of USART
 * @param pData Pointer to store the received byte
 */
Std_ReturnType Uart_ReadBytePolling(Uart_ChannelType Channel, uint8* pData)
{
    //Check Driver Status , Uart Read available when READY, TX_BUSY
    if(UartDriverStatus[Channel] == UART_DRIVER_UNINIT || UartDriverStatus[Channel] == UART_DRIVER_ERROR 
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_RX
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX_RX)
    {
        return E_NOT_OK;
    }

    //Check parameters
    if(pData == NULL_PTR)
    {
        return E_NOT_OK;
    }

    //Update Driver Status
    if(UartDriverStatus[Channel] == UART_DRIVER_READY)
    {
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_RX;
    }
    else
    {
        //At here Driver Status is in UART_DRIVER_BUSY_TX
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX_RX;
    }

    UART_Reg_TypeDef_t* Instance = UsartTable[Channel];
    //Implement RX Processing
    while(!(Instance->SR & USART_SR_RXNE))
    {
        //timeout
    }

    *pData = (uint8)Instance->DR;
    
    if(UartDriverStatus[Channel] == UART_DRIVER_BUSY_RX)
    {
        UartDriverStatus[Channel] = UART_DRIVER_READY;
    }
    else if(UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX_RX)
    {
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX;
    }

    return E_OK;
}

/**
 * @brief Read message which have many bytes
 * @param Channel
 * @param pData : pointer to data
 * @param Length : length of data will be received
 * @return Std_ReturnType
 */
Std_ReturnType Uart_ReadMessagePolling(Uart_ChannelType Channel, uint8* pData, uint16 Length)
{
    //Check Driver Status , Uart Read available when READY, TX_BUSY
    if(UartDriverStatus[Channel] == UART_DRIVER_UNINIT || UartDriverStatus[Channel] == UART_DRIVER_ERROR 
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_RX
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX_RX)
    {
        return E_NOT_OK;
    }

    //Check parameters
    if(pData == NULL_PTR)
    {
        return E_NOT_OK;
    }

    //Update Driver Status
    if(UartDriverStatus[Channel] == UART_DRIVER_READY)
    {
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_RX;
    }
    else
    {
        //At here Driver Status is in UART_DRIVER_BUSY_TX
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX_RX;
    }

    UART_Reg_TypeDef_t* Instance = UsartTable[Channel];

    //Implemnt RX Process
    for(uint16 i = 0 ; i < Length ; i++)
    {
        while(!(Instance->SR & USART_SR_RXNE))
        {
            //timeout
        }
        pData[i] = (uint8)Instance->DR;
    }
    //Recover previous status
    if(UartDriverStatus[Channel] == UART_DRIVER_BUSY_RX)
    {
        UartDriverStatus[Channel] = UART_DRIVER_READY;
    }
    else if(UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX_RX)
    {
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX;
    }

    return E_OK;
}

/**
 * 
 */
Std_ReturnType Uart_WriteInterrupt(Uart_ChannelType Channel, uint8* pData, uint16 Length)
{
    //Check Status
    if(UartDriverStatus[Channel] == UART_DRIVER_UNINIT || UartDriverStatus[Channel] == UART_DRIVER_ERROR 
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX_RX)
    {
        return E_NOT_OK;
    }
    //Validate parameters
    if(pData == NULL_PTR || Length == 0)
    {
        return E_NOT_OK;
    }

    //Update Driver Status
    if(UartDriverStatus[Channel] == UART_DRIVER_READY)
    {
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX;
    }
    else
    {
        //At here, UART_DRIVER_BUSY_RX
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX_RX;
    }
    //Get Uart Instance from UsartTable
    UART_Reg_TypeDef_t* Instance = UsartTable[Channel];
    //Save corresponding uart context
    Uart_ContextTable[Channel].TxBuffer = pData;
    Uart_ContextTable[Channel].TxLength = Length;
    Uart_ContextTable[Channel].TxIndex = 0U;

    //Enable TX Interrupt
    Instance->CR1 |= USART_CR1_TXEIE;
    return E_OK;
}

/**
 * 
 */
Std_ReturnType Uart_ReadInterrupt(Uart_ChannelType Channel, uint8* pData, uint16 Length)
{
    //Check Status
    if(UartDriverStatus[Channel] == UART_DRIVER_UNINIT || UartDriverStatus[Channel] == UART_DRIVER_ERROR 
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_RX
                                    || UartDriverStatus[Channel] == UART_DRIVER_BUSY_TX_RX)
    {
        return E_NOT_OK;
    }
    //Validate parameters
    if(pData == NULL_PTR || Length == 0)
    {
        return E_NOT_OK;
    }
    //Update Driver Status
    if(UartDriverStatus[Channel] == UART_DRIVER_READY) 
    {
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_RX;
    }
    else
    {
        UartDriverStatus[Channel] = UART_DRIVER_BUSY_TX_RX;
    }

    UART_Reg_TypeDef_t* Instance = UsartTable[Channel];
    //Save uart Context
    Uart_ContextTable[Channel].RxBuffer = pData;
    Uart_ContextTable[Channel].RxLength = Length;
    Uart_ContextTable[Channel].RxIndex  = 0U;
    
    Instance->CR1 |= USART_CR1_RXNEIE;
    return E_OK;
}

/**
 * 
 */
Std_ReturnType Uart_RegisterRxCompleteCallback(Uart_ChannelType Channel ,void* pvFunction)
{   
    if(Channel >= UART_CHANNEL_NUMBER || pvFunction == NULL_PTR)
    {
        return E_NOT_OK;
    }

    Uart_ContextTable[Channel].Uart_RxCompleteCallback = pvFunction;

    return E_OK;
}

/**
 * 
 */
Std_ReturnType Uart_RegisterTxCompleteCallback(Uart_ChannelType Channel, void* pvFunction)
{
    if(Channel >= UART_CHANNEL_NUMBER || pvFunction == NULL_PTR)
    {
        return E_NOT_OK;
    }

    Uart_ContextTable[Channel].Uart_TxCompleteCallback = pvFunction;

    return E_OK;
}
