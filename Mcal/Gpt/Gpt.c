#include "Gpt.h"
#include "Mcu.h"
#include "nvic.h"
#include "stm32f407xxx_rcc.h"

/*Gpt Configuration */
const Gpt_ConfigType* GptConfigurationPtr = NULL_PTR;

/**
 * @brief Holds the status of the Gpt driver
 */
Gpt_DriverStatusType GptDriverStatus= GPT_DRIVER_UNINIT;

/**
 * @brief Holds the mode of the Gpt driver
 */
Gpt_ModeType GptDriverMode;

/**
 * @brief Holds the runtime status of each Gpt channel
 * @note Gpt_ChannelRuntimeType is a structure that contains the status
 *  and notification enabled flag for each channel.
 *  The array size is determined by the number of channels defined in the configuration.
 */
Gpt_ChannelRuntimeType GptChannelRuntime[GPT_CHANNEL_NUMBER];

/**
 * @brief Array of pointers to the GPT register instances
 */
GPT_Reg_TypeDef_t* GptTable[GPT_CHANNEL_NUMBER] = 
{
    TIM2,
    TIM3,
    TIM4,
    TIM5,
};

static IRQn_Type Gpt_IrqTable[GPT_CHANNEL_NUMBER] = 
{
    TIM2_IRQn,                 
    TIM3_IRQn,                
    TIM4_IRQn,
    TIM5_IRQn
};

/**
 * @brief Enables the clock for the specified timer channel
 * @param ChannelId The ID of the timer channel for which to enable the clock
 */
static inline void Gpt_lEnableClock(Gpt_ChannelType ChannelId)
{
    switch(ChannelId)
    {
        case GPT_CHANNEL_0 :
            RCC_ENABLE_TIM2_CLK();
            break;
        case GPT_CHANNEL_1 :
            RCC_ENABLE_TIM3_CLK();
            break;
        case GPT_CHANNEL_2 :
            RCC_ENABLE_TIM4_CLK();
            break;
        case GPT_CHANNEL_3 :
            RCC_ENABLE_TIM5_CLK();
            break;
        
        default:
            break;
    }
}

/**
 * @brief Configures the counter mode for the specified timer channel
 * @param ChannelId The ID of the timer channel to configure
 * @param ChannelMode The desired counter mode (one-shot or continuous)
 */
static inline void Gpt_lConfigureCounterMode(Gpt_ChannelType ChannelId, Gpt_ChannelModeType ChannelMode)
{
    if(ChannelMode == GPT_CHANNEL_MODE_ONESHOT)
    {
        GptTable[ChannelId]->CR1 |= TIM_CR1_OPM; // Counter stops counting at the next update event (clearing the bit CEN
    }
    else if(ChannelMode == GPT_CHANNEL_MODE_CONTINUOUS)
    {
        GptTable[ChannelId]->CR1 &= ~TIM_CR1_OPM;//0: Counter is not stopped at update event
    }
}
/**
 * @brief Initializes the specified timer channel
 * @param ChannelConfigPtr Pointer to the channel configuration structure
 */
static inline void Gpt_lInitChannel(const Gpt_ChannelConfigType* ChannelConfigPtr)
{
    GPT_Reg_TypeDef_t* Instance = GptTable[ChannelConfigPtr->ChannelId];
    //Enable Timer Clock
    Gpt_lEnableClock(ChannelConfigPtr->ChannelId);
    //Disable Counter
    Instance->CR1 &= ~TIM_CR1_CEN;
    Gpt_lConfigureCounterMode(ChannelConfigPtr->ChannelId,ChannelConfigPtr->ChannelMode);
    //Direction: default up counting
    Instance->CR1 &= ~TIM_CR1_DIR; //0: Counter used as upcounter
    //Prescaler
    Instance->PSC = (ChannelConfigPtr->Prescaler - 1U);
    Instance->EGR |= TIM_EGR_UG;
    //Reset CNT
    Instance->CNT = 0;
    //Clear Update Flag
    Instance->SR &= ~TIM_SR_UIF;
    //Disable Interrupt
    Instance->DIER &= ~TIM_DIER_UIE;//Update event Interrupt
    //Update Disable
    Instance->CR1 &= ~TIM_CR1_UDIS;
    //Update Request Source
    Instance->CR1 |= TIM_CR1_URS;//1: Only counter overflow/underflow generates an update interrupt or DMA request if enabled.

    //Enable NVIC 
    Nvic_EnableIRQ(Gpt_IrqTable[ChannelConfigPtr->ChannelId]);
    //Update Channel Runtime Status
    GptChannelRuntime[ChannelConfigPtr->ChannelId].Status = GPT_CHANNEL_STOPPED;
    GptChannelRuntime[ChannelConfigPtr->ChannelId].NotificationEnabled = FALSE;
}

/**
 * @brief Initializes the Gpt driver
 * @param ConfigPtr Pointer to the configuration structure
 */
void Gpt_Init(const Gpt_ConfigType* ConfigPtr)
{
    if(ConfigPtr == NULL_PTR || GptDriverStatus == GPT_DRIVER_INIT)
    {
        return;
    }

    GptConfigurationPtr = ConfigPtr;

    for(uint8 i = 0 ; i < GptConfigurationPtr->ChannelCfgNumber ; i++)
    {
        Gpt_lInitChannel(&GptConfigurationPtr->Channels[i]);
    }

    //Update Driver Status
    GptDriverStatus = GPT_DRIVER_INIT;
    GptDriverMode = GPT_MODE_NORMAL;
}

/**
 * @brief Converts milliseconds to timer ticks for the specified channel
 * @param Channel The ID of the timer channel
 * @param TimeMs The time in milliseconds
 * @return The equivalent time in timer ticks
 */
Gpt_ValueType Gpt_MsToTicks(Gpt_ChannelType Channel, uint32 TimeMs)
{
    if ((Channel >= GPT_CHANNEL_NUMBER) || (TimeMs == 0U))
    {
        return 0U;
    }

    uint32 Fpclk1 = Mcu_GetPclk1Freq();
    uint32 Ftimer;
    uint32 TickPerMs;

    if (Mcu_GetSysClkFreq() > Fpclk1)
    {
        Ftimer = 2U * Fpclk1;
    }
    else
    {
        Ftimer = Fpclk1;
    }

    //Split into two steps to avoid uint32 overflow.
    TickPerMs = Ftimer / GptConfigurationPtr->Channels[Channel].Prescaler; //Freq after prescaler
    TickPerMs /= 1000U;

    return (Gpt_ValueType)(TickPerMs * TimeMs);
}

/**
 * 
 */
Gpt_ValueType Gpt_TicksToMs(Gpt_ChannelType Channel, uint32 Ticks)
{
    if ((Channel >= GPT_CHANNEL_NUMBER) || (Ticks == 0U))
    {
        return 0U;
    }

    uint32 Fpclk1 = Mcu_GetPclk1Freq();
    uint32 Ftimer;
    uint32 TickPerMs;

    if (Mcu_GetSysClkFreq() > Fpclk1)
    {
        Ftimer = 2U * Fpclk1;
    }
    else
    {
        Ftimer = Fpclk1;
    }

    //Split into two steps to avoid uint32 overflow.
    TickPerMs = Ftimer / GptConfigurationPtr->Channels[Channel].Prescaler; //Freq after prescaler
    TickPerMs /= 1000U;

    if(TickPerMs == 0)
    {
        return 0;
    }

    return (Gpt_ValueType)(Ticks/TickPerMs);
}

/**
 * @brief Starts the specified timer channel
 * @param Channel The ID of the timer channel to start
 * @param Value The value to load into the auto-reload register
 */
void Gpt_StartTimer(Gpt_ChannelType Channel, Gpt_ValueType Value)
{
    //Check Driver Status and Channel ID
    if(GptDriverStatus != GPT_DRIVER_INIT || Channel >= GPT_CHANNEL_NUMBER || Value == 0)
    {
        return;
    }

    GPT_Reg_TypeDef_t *Instance = GptTable[Channel];
    //Disable Timer
    Instance->CR1 &= ~TIM_CR1_CEN;

    //Load ARR
    Instance->ARR = Value;

    //Generate Update
    Instance->EGR |= TIM_EGR_UG;

    //Reset CNT 
    Instance->CNT = 0;

    //Clear UIF
    Instance->SR &= ~TIM_SR_UIF;

    //Interrupt Enable
    if(GptChannelRuntime[Channel].NotificationEnabled)
    {
        Instance->DIER |= TIM_DIER_UIE;
    }
    else
    {
        Instance->DIER &= ~TIM_DIER_UIE;
    }

    //Enable Counter
    Instance->CR1 |= TIM_CR1_CEN;

    //Update Channel Status
    GptChannelRuntime[Channel].Status = GPT_CHANNEL_RUNNING;
}

/**
 * @brief Stops the specified timer channel
 * @param Channel The ID of the timer channel to stop
 */
void Gpt_StopTimer(Gpt_ChannelType Channel)
{
    //Check Condition
    if(GptDriverStatus != GPT_DRIVER_INIT || GptDriverMode == GPT_MODE_SLEEP || Channel >= GPT_CHANNEL_NUMBER)
    {
        return;
    }
    //Channel is stopped -> return
    if(GptChannelRuntime[Channel].Status == GPT_CHANNEL_STOPPED)
    {
        return;
    }

    GPT_Reg_TypeDef_t* Instance = GptTable[Channel];
    //Disable Counter
    Instance->CR1 &= ~TIM_CR1_CEN;

    //Disable Update Event Interrupt
    Instance->DIER &= ~TIM_DIER_UIE;

    //Clear Update Flag
    Instance->SR &= ~TIM_SR_UIF;

    //Update Channel Status
    GptChannelRuntime[Channel].Status = GPT_CHANNEL_STOPPED;
}

/**
 * @brief Gets the elapsed time for the specified timer channel
 * @param Channel The ID of the timer channel
 * @return The elapsed time for the specified timer channel
 */
Gpt_ValueType Gpt_GetTimeElapsed(Gpt_ChannelType Channel)
{
    //Check Condition
    if(GptDriverStatus != GPT_DRIVER_INIT || GptDriverMode == GPT_MODE_SLEEP || Channel >= GPT_CHANNEL_NUMBER)
    {
        return 0;
    }

    GPT_Reg_TypeDef_t* Instance = GptTable[Channel];
    return Instance->CNT;
}

/**
 * @brief Gets the remaining time for the specified timer channel
 * @param Channel The ID of the timer channel
 * @return The remaining time for the specified timer channel
 */
Gpt_ValueType Gpt_GetTimeRemaining(Gpt_ChannelType Channel)
{
    //Check Condition
    if(GptDriverStatus != GPT_DRIVER_INIT || GptDriverMode == GPT_MODE_SLEEP || Channel >= GPT_CHANNEL_NUMBER)
    {
        return 0;
    }

    GPT_Reg_TypeDef_t* Instance = GptTable[Channel];
    return (Instance->ARR - Instance->CNT);
}

/**
 * @brief Enables notification for the specified timer channel
 * @param Channel The ID of the timer channel for which to enable notification
 */
void Gpt_EnableNotification(Gpt_ChannelType Channel)
{
    //Check Condition
    if(GptDriverStatus != GPT_DRIVER_INIT || GptDriverMode == GPT_MODE_SLEEP || Channel >= GPT_CHANNEL_NUMBER)
    {
        return;
    }

    GPT_Reg_TypeDef_t* Instance = GptTable[Channel];
    //Enable Update Event Interrupt
    Instance->DIER |= TIM_DIER_UIE;

    //Update Channel Runtime Status
    GptChannelRuntime[Channel].NotificationEnabled = TRUE;
}

/**
 * @brief Disables notification for the specified timer channel
 * @param Channel The ID of the timer channel for which to disable notification
 */
void Gpt_DisableNotification(Gpt_ChannelType Channel)
{
    //Check Condition
    if(GptDriverStatus != GPT_DRIVER_INIT || GptDriverMode == GPT_MODE_SLEEP || Channel >= GPT_CHANNEL_NUMBER)
    {
        return;
    }

    GPT_Reg_TypeDef_t* Instance = GptTable[Channel];
    //Disable Update Event Interrupt
    Instance->DIER &= ~TIM_DIER_UIE;

    //Update Channel Runtime Status
    GptChannelRuntime[Channel].NotificationEnabled = FALSE;
}