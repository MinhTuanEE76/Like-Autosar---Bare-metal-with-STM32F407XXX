#include "Gpt_PBCfg.h"

/**/
static const Gpt_ChannelConfigType GptChannelConfigSet[] = 
{
    {
        .ChannelId = GPT_CHANNEL_0,
        .ChannelMode = GPT_CHANNEL_MODE_CONTINUOUS,
        .Prescaler  = 84U,
    }
    ,
    {
        .ChannelId = GPT_CHANNEL_1,
        .ChannelMode = GPT_CHANNEL_MODE_ONESHOT,
        .Prescaler  = 84U,
    },
    {
        .ChannelId = GPT_CHANNEL_2,
        .ChannelMode = GPT_CHANNEL_MODE_ONESHOT,
        .Prescaler  = 84U,
    }
    ,
    {
        .ChannelId = GPT_CHANNEL_3,
        .ChannelMode = GPT_CHANNEL_MODE_ONESHOT,
        .Prescaler  = 84U,
    }
};

/**/
const Gpt_ConfigType GptDriverConfigSet = 
{
    .Channels = GptChannelConfigSet,
    .ChannelCfgNumber = 2U
};

