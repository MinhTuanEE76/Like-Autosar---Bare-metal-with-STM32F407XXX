#ifndef __GPT_TYPES_H__
#define __GPT_TYPES_H__

#include "stm32f407xxx_gpt.h"

/*Numeric ID of a GPT channel.*/
typedef uint8 Gpt_ChannelType;
/*Type for reading and setting the timer values (in number of ticks)*/
typedef uint32 Gpt_ValueType;

/**
 * @brief Modes of the GPT driver
 */
typedef enum
{
    GPT_MODE_NORMAL = 0U, // Normal operation mode of the GPT
    GPT_MODE_SLEEP        //Operation for reduced power operation mode.
} Gpt_ModeType;

typedef enum
{
    GPT_PREDEF_TIMER_1US_16BIT = 0x00U, //GPT Predef Timer with tick duration 1µs and range 16bit 
    GPT_PREDEF_TIMER_1US_24BIT        , //          .....
    GPT_PREDEF_TIMER_1US_32BIT        ,
    GPT_PREDEF_TIMER_100US_32BIT
} Gpt_PredefTimerType;

/**
 * @brief Mode of hardware Timer operation
 */
typedef enum
{
    GPT_CHANNEL_MODE_ONESHOT = 0U,
    GPT_CHANNEL_MODE_CONTINUOUS ,
} Gpt_ChannelModeType;


/*Timer Prescaler 16 bit*/
typedef uint16 Gpt_PrescalerType;


/**/
typedef enum
{
    GPT_CHANNEL_STOPPED = 0U,
    GPT_CHANNEL_RUNNING,
    GPT_CHANNEL_EXPIRED
} Gpt_ChannelStatusType;

/**/
typedef enum
{
    GPT_DRIVER_UNINIT = 0U,
    GPT_DRIVER_INIT
} Gpt_DriverStatusType;

/**
 * 
 */
typedef struct
{
    Gpt_ChannelStatusType Status;
    boolean NotificationEnabled;
} Gpt_ChannelRuntimeType;

typedef struct
{
    Gpt_ChannelType         ChannelId;
    Gpt_ChannelModeType     ChannelMode;
    Gpt_PrescalerType       Prescaler;
} Gpt_ChannelConfigType;

/**
 * @note Implementation specific configuration data structure
 */
typedef struct
{
    const Gpt_ChannelConfigType *Channels;
    uint8 ChannelCfgNumber;
} Gpt_ConfigType;

#endif /*Gpt_Type */