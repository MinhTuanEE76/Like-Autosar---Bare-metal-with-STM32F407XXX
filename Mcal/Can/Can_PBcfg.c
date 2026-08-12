#include "Can_PBcfg.h"

/*-----------------------------------------CAN1------------------------------------------------*/

/**
 * @note Baudrate Configuration Sets - CAN1
 */
const Can_ControllerBaudrateConfigType CanControllerBaudrateConfigSet_CAN1[] = 
{
    /*Configuration 1 - 1Mbps*/
    {
        .CanControllerBaudRate = 1000000U,
        .CanControllerBaudRateConfigID = CAN_BAUDRATE_CONNFIG_1MBPS,

        .CanContrllerBrp = 3U,
        .CanControllerProSeg = 6U,
        .CanControllerSeg1 = 5U,
        .CanControllerSeg2 = 2U,
        .CanControllerSyncJumpWidth = 1U
    }
    ,
    /*Configuration 2 - 500Kbps*/
    {
        .CanControllerBaudRate = 500000U,
        .CanControllerBaudRateConfigID = CAN_BAUDRATE_CONNFIG_500KBPS,

        .CanContrllerBrp = 6U,
        .CanControllerProSeg = 6U,
        .CanControllerSeg1 = 5U,
        .CanControllerSeg2 = 2U,
        .CanControllerSyncJumpWidth = 1U
    }
    ,
    /*Configuration 3 - 250Kbps*/
    {
        .CanControllerBaudRate = 250000U,
        .CanControllerBaudRateConfigID = CAN_BAUDRATE_CONNFIG_250KBPS,

        .CanContrllerBrp = 12U,
        .CanControllerProSeg = 6U,
        .CanControllerSeg1 = 5U,
        .CanControllerSeg2 = 2U,
        .CanControllerSyncJumpWidth = 1U
    }
};

/**
 * @note Hardware Object Configuration Sets - CAN1
 */
const Can_HardwareObjectConfigType CanControllerHardwareObjectConfigSet_CAN1[] = 
{
    {
        .CanObjectId = CAN1_OBJECT_HTH_TX_MAIBOX0,
        .CanObjectType = CAN_OBJECT_TYPE_TRANSMIT,
        
        .Can_IdType = CAN_ID_TYPE_STANDARD,
    }
    ,
    {
        .CanObjectId = CAN_OBJECT_HRH_ENERGY_LEVEL,
        .CanObjectType = CAN_OBJECT_TYPE_RECEIVE,
    
        .CanFilterIndex = CAN_FILTER_INDEX_HRH_ENERGY,
        .CanFilterMaskRef  = 0x7FFU, 
        .CanFilterCodeRef  = 0x100U
    }
};

/*---------------------------------------------CAN2-----------------------------------------------*/

/**
 * @note Baudrate Configuration Sets - CAN2
 */
const Can_ControllerBaudrateConfigType CanControllerBaudrateConfigSet_CAN2[] = 
{
    /*Configuration 1 - 1Mbps*/
    {
        .CanControllerBaudRate = 1000000U,
        .CanContrllerBrp    = 3U,
        .CanControllerBaudRateConfigID = CAN_BAUDRATE_CONNFIG_1MBPS,

        .CanControllerProSeg = 6U,
        .CanControllerSeg1 = 5U,
        .CanControllerSeg2 = 2U,
        .CanControllerSyncJumpWidth = 1U
        
    }
    ,
    /*Configuration 2 - 500Kbps*/
    {
        .CanControllerBaudRate = 500000U,
        .CanContrllerBrp    = 6U,
        .CanControllerBaudRateConfigID = CAN_BAUDRATE_CONNFIG_500KBPS,

        .CanControllerProSeg = 6U,
        .CanControllerSeg1 = 5U,
        .CanControllerSeg2 = 2U,
        .CanControllerSyncJumpWidth = 1U
    }
    ,
    /*Configuration 3 - 250Kbps*/
    {
        .CanControllerBaudRate = 250000U,
        .CanControllerBaudRateConfigID = CAN_BAUDRATE_CONNFIG_250KBPS,

        .CanContrllerBrp = 12U,
        .CanControllerProSeg = 6U,
        .CanControllerSeg1 = 5U,
        .CanControllerSeg2 = 2U,
        .CanControllerSyncJumpWidth = 1U
    }
};

/*--------------------------------------------------------------------------------------------------*/

/**
 * @note Hardware Object Configuration Sets - CAN2
 */
const Can_HardwareObjectConfigType CanControllerHardwareObjectConfigSet_CAN2[] = 
{
    {
        .CanObjectId = CAN2_OBJECT_HTH_TX_MAILBOX0,
        .CanObjectType = CAN_OBJECT_TYPE_TRANSMIT,
        
        .Can_IdType = CAN_ID_TYPE_STANDARD,
    }
    ,
    {
        .CanObjectId = CAN_OBJECT_HRH_ENERGY_LEVEL,
        .CanObjectType = CAN_OBJECT_TYPE_RECEIVE,
    
        .CanFilterMaskRef  = 0x7FFU, 
        .CanFilterCodeRef  = 0x100U
    }
};

/*==================================================================================================*/

/**
 * 
 */ 
const Can_ControllerConfigType CanControllerConfigSet[] = 
{
    {
        .CanControllerId = CAN_CONTROLLER_ID1,

        .CanControllerBaudrateConfigPtr = CanControllerBaudrateConfigSet_CAN1,
        .CanControllerBaudrateConfigCount = 3U,
        .CanControllerBaudrateConfigId = CAN_BAUDRATE_CONNFIG_500KBPS,

        .CanBusOffProcessing = FALSE,
        .CanRxProcessing = FALSE,
        .CanTxProcessing = FALSE,
        .CanWakeupProcessing = FALSE,
        .CanWakeupSupport = FALSE,

        .CanControllerActivation = FALSE,

        .CanHardwareObjectPtr = CanControllerHardwareObjectConfigSet_CAN1,
        .CanHardwareObjectCount = 2U
    }
    ,
    /*CAN2 Controller Configuration*/
    {
        .CanControllerId = CAN_CONTROLLER_ID2,

        .CanControllerBaudrateConfigPtr = CanControllerBaudrateConfigSet_CAN2,
        .CanControllerBaudrateConfigCount = 3U,
        .CanControllerBaudrateConfigId = CAN_BAUDRATE_CONNFIG_500KBPS,

        .CanBusOffProcessing = FALSE,
        .CanRxProcessing = FALSE,
        .CanTxProcessing = FALSE,
        .CanWakeupProcessing = FALSE,
        .CanWakeupSupport = FALSE,

        .CanControllerActivation = FALSE,

        .CanHardwareObjectPtr = CanControllerHardwareObjectConfigSet_CAN2,
        .CanHardwareObjectCount = 2U
    }
};

/**
 *  
 */
const Can_ConfigType CanConfigPtr = 
{
    .CanControllerCount = 1U,
    .CanConfigSetPtr = CanControllerConfigSet
}; 