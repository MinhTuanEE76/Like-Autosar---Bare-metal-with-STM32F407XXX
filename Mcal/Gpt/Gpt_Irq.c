#include "Gpt.h"


extern GPT_Reg_TypeDef_t* GptTable[GPT_CHANNEL_NUMBER];

void (*Gpt_CallbackFunction[GPT_CHANNEL_NUMBER])(void) = {NULL_PTR};


static void Gpt_lIsrHandler(Gpt_ChannelType Channel)
{
    GPT_Reg_TypeDef_t* Instance = GptTable[Channel];
    if(Instance->SR & TIM_SR_UIF)
    {
        //Clear Update Event Flag
        Instance->SR &= ~TIM_SR_UIF;
        if(Gpt_CallbackFunction[Channel] != NULL_PTR)
        {
            Gpt_CallbackFunction[Channel]();
        }
    }
}


void TIM2_IRQHandler(void)
{
    Gpt_lIsrHandler(GPT_CHANNEL_0);
}
void TIM3_IRQHandler(void)
{
    Gpt_lIsrHandler(GPT_CHANNEL_1);
}
void TIM4_IRQHandler(void)
{
    Gpt_lIsrHandler(GPT_CHANNEL_2);
}
void TIM5_IRQHandler(void)
{
    Gpt_lIsrHandler(GPT_CHANNEL_3);
}


