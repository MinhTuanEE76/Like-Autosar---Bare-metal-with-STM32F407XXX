#ifndef __CAN_PBCFG_H
#define __CAN_PBCFG_H

#include "Can_GeneralTypes.h"

/* CAN Filter Bank */
#define CAN_FILTER_BANK_0     0U
#define CAN_FILTER_BANK_1     1U
#define CAN_FILTER_BANK_2     2U
#define CAN_FILTER_BANK_3     3U
#define CAN_FILTER_BANK_4     4U
#define CAN_FILTER_BANK_5     5U
#define CAN_FILTER_BANK_6     6U
#define CAN_FILTER_BANK_7     7U
#define CAN_FILTER_BANK_8     8U
#define CAN_FILTER_BANK_9     9U
#define CAN_FILTER_BANK_10    10U
#define CAN_FILTER_BANK_11    11U
#define CAN_FILTER_BANK_12    12U
#define CAN_FILTER_BANK_13    13U
#define CAN_FILTER_BANK_14    14U
#define CAN_FILTER_BANK_15    15U
#define CAN_FILTER_BANK_16    16U
#define CAN_FILTER_BANK_17    17U
#define CAN_FILTER_BANK_18    18U
#define CAN_FILTER_BANK_19    19U
#define CAN_FILTER_BANK_20    20U
#define CAN_FILTER_BANK_21    21U
#define CAN_FILTER_BANK_22    22U
#define CAN_FILTER_BANK_23    23U
#define CAN_FILTER_BANK_24    24U
#define CAN_FILTER_BANK_25    25U
#define CAN_FILTER_BANK_26    26U
#define CAN_FILTER_BANK_27    27U

#define CAN_FILTER_BANK_COUNT 28U

/*Define CAN Controller ID*/
#define CAN_CONTROLLER_ID1      0U
#define CAN_CONTROLLER_ID2      1U
#define CAN_CONTROLLER_NUMBER   2U

/*Define Baudrate Config ID*/
#define CAN_BAUDRATE_CONNFIG_1MBPS      0U
#define CAN_BAUDRATE_CONNFIG_500KBPS    1U
#define CAN_BAUDRATE_CONNFIG_250KBPS    2U

/*Define CAN Object ID*/
#define CAN_OBJECT_HRH_SPEED            0U
#define CAN_OBJECT_HRH_TEMP             1U
#define CAN_OBJECT_HRH_ENERGY_LEVEL     2U

/**
 * [15:14] : Can Controller ID
 * [13:12] : Tx Mailbox ID
 */
#define CAN1_OBJECT_HTH_TX_MAIBOX0      (Can_HwHandleType)((CAN_CONTROLLER_ID1 << 14U) | (0 << 12U) )
#define CAN1_OBJECT_HTH_TX_MAIBOX1      (Can_HwHandleType)((CAN_CONTROLLER_ID1 << 14U) | (1 << 12U) )
#define CAN1_OBJECT_HTH_TX_MAIBOX2      (Can_HwHandleType)((CAN_CONTROLLER_ID1 << 14U) | (2 << 12U) )

#define CAN2_OBJECT_HTH_TX_MAILBOX0     (Can_HwHandleType)((CAN_CONTROLLER_ID2 << 14U) | (0 << 12U) )
#define CAN2_OBJECT_HTH_TX_MAILBOX1     (Can_HwHandleType)((CAN_CONTROLLER_ID2 << 14U) | (1 << 12U) )
#define CAN2_OBJECT_HTH_TX_MAILBOX2     (Can_HwHandleType)((CAN_CONTROLLER_ID2 << 14U) | (2 << 12U) )
/*........................*/

#define CAN_FILTER_INDEX_HRH_SPEED      CAN_FILTER_BANK_0
#define CAN_FILTER_INDEX_HRH_TEMP       CAN_FILTER_BANK_1
#define CAN_FILTER_INDEX_HRH_ENERGY     CAN_FILTER_BANK_2

#define CAN_TX_MAILBOX_NUMBER           3U




extern const Can_ControllerBaudrateConfigType CanControllerBaudrateConfigSet_CAN1[];
extern const Can_ControllerBaudrateConfigType CanControllerBaudrateConfigSet_CAN2[];

extern const Can_ConfigType CanConfigPtr;



#endif