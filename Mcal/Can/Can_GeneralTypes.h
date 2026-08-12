#ifndef __CAN_TYPES_H__
#define __CAN_TYPES_H__

#include "Std_Types.h"
#include "Com_StackTypes.h"


/*=========================================Can_PduType========================================*/
/**
 * @note [SWS_Can_00416]
 * @brief Represents the identifier of an L-PDU.
 * The two most significant bits specify the frame type:
 * 00 - CAN message with Standard CAN ID
 * 01 - CAN FD frame with Standard CAN ID
 * 10 - CAN message with Extended CAN ID
 * 11 - CAN FD frame with Extended CAN ID
 */
typedef uint32 Can_IdType;

/**
 * @note Can_IdTypeType contains representative value to Can_IdType
 */
typedef enum
{
    CAN_ID_TYPE_STANDARD = 0,   /* 11-bit ID */
    CAN_ID_TYPE_EXTENDED,       /* 29-bit ID */
    CAN_ID_TYPE_MIXED
} Can_IdTypeType;

/**
 * @note [SWS_Can_00429]
 * @brief Represents the handle for a hardware object (e.g., a CAN controller or a message buffer).
 * This type is used to identify specific hardware resources within the CAN driver.
 */
typedef uint16 Can_HwHandleType; /* Type for hardware object handles */

typedef enum
{
    CAN_OBJECT_TYPE_RECEIVE = 0,
    CAN_OBJECT_TYPE_TRANSMIT
} Can_ObjectType;

/**
 * @note [SWS_Can_00415]
 * @brief Structure for CAN PDU (Protocol Data Unit)
 * Description: This is the type of the data structure used to represent a CAN message
 * in the driver interface.
 * This type unites PduId(swPduHandle),SduLength(length),SduData(sdu),and CanId(id) for any CANL-SDU.
 */
typedef struct
{
    PduIdType swPduHandle; /* Unique ID for the PDU */
    uint8 length;          /* Length of the CAN message in bytes */
    Can_IdType id;         /* CAN identifier (11-bit or 29-bit) */
    uint8* sdu;           /* Pointer to the CAN message data (up to 8 bytes) */
} Can_PduType; 
/*=========================================Can_PduType========================================*/

/*=========================================Can_HwType========================================*/

/**
 * @brief Structure for CAN hardware-specific information
 * @note [SWS_CAN_00496]
 * Description: This is the type of the data structure used to represent hardware-specific information
 */
typedef struct
{
    Can_IdType CanId ;        /* Standard/Extended CANID of CANL-PDU */
    Can_HwHandleType Hoh;     /* ID of the corresponding Hardware Object Range */
    uint8 ControllerId;       /* ID of the corresponding CAN controller */
} Can_HwType;

/*=========================================Can_HwType========================================*/

/**
 * @brief Enumeration for CAN error states
 * @note [SWS_Can_91003] 
 * Description: This enumeration defines the possible error states of a CAN controller.
 */
typedef enum
{
    CAN_ERRORSTATE_ACTIVE , //The CAN controller takes fully part in communication.
    CAN_ERRORSTATE_PASSIVE, //The CAN controller takes part in communication but with limited functionality.
    CAN_ERRORSTATE_BUSOFF   //The CAN controller is switched off and does not take part in communication.
} Can_ErrorStateType;

/**
 * @note [SWS_Can_91013] 
 * @brief Enumeration for CAN controller states
 * Description: This enumeration defines the possible states of a CAN controller.
 */
typedef enum
{
    CAN_CS_UNINIT = 0x00U,  // The CAN controller is uninitialized
    CAN_CS_STARTED,   // The CAN controller is started and operational
    CAN_CS_STOPPED,   // The CAN controller is stopped and not operational
    CAN_CS_SLEEP      // The CAN controller is in sleep mode (if supported)
} Can_ControllerStateType;

/**
 * @note [SWS_Can_91021]
 * @brief Enumeration for CAN error types
 * Description: This enumeration defines the possible error types that can occur during CAN communication.
 */
typedef enum
{
    CAN_ERROR_BIT_MONITORING1 = 0x01U,      //A 0 was transmitted and a 1 was readback
    CAN_ERROR_BIT_MONITORING2 = 0x02U,      //A 1 was transmitted and a 0 was readback, or a dominant level was expected but a recessive level was read back
    CAN_ERROR_BIT             = 0x03U,      //The HW detected a bit error during transmission or reception
    CAN_ERROR_CHECK_ACK_FAILED,             //Acknowledgment check failed
    CAN_ERROR_ACK_DELIMITER   ,             //Acknowledgement delimiter check failed
    CAN_ERROR_ARBITRATION_LOST,             //Arbitration lost during transmission
    CAN_ERROR_OVERLOAD        ,             //Overload condition occurred   
    CAN_ERROR_CHECK_FORM_FAILED,            //Form check failed (e.g., fixed format of the CAN frame is not met)    
    CAN_ERROR_CHECK_STUFFING_FAILED,        //Stuffing check failed (e.g., more than 5 consecutive bits of the same level were detected)
    CAN_ERROR_CHECK_CRC_FAILED,             //CRC check failed (e.g., the calculated CRC value does not match the received CRC value)
    CAN_ERROR_BUS_LOCK                      //Bus lock condition occurred (e.g., the CAN controller has entered a bus-off state due to excessive errors)
} Can_ErrorType;

/**
 * @note [SWS_CAN_91029]
 * @brief Structure for CAN timestamp
 * Description: This is the type of the data structure used to represent a timestamp for CAN messages 
 */
typedef struct
{
    uint32 nanoseconds;
    uint32 seconds;
} Can_TimeStampType;

/*==================================ENd types defined by AUTOSAR======================================*/

/*---------------------------------------Define enums used in struct----------------------------------*/
/**
 * 
 */
typedef enum
{
    CAN_RX_FIFO0 = 0U,
    CAN_RX_FIFO1
} Can_RxFifoAssignmentType;



/**
 * @note Can Controller BaudRate Config Struct
 */
typedef struct
{
    uint32 CanControllerBaudRate;
    uint8  CanControllerBaudRateConfigID;

    uint8  CanControllerProSeg;
    uint8  CanControllerSeg1;
    uint8  CanControllerSeg2;
    uint8  CanControllerSyncJumpWidth;
    uint8  CanContrllerBrp;

} Can_ControllerBaudrateConfigType;

/**
 * @note SWS_Can_00354 - Can Hardware Object container
 * @brief CAN HARDWARE OBJECT CONFIG
 */
typedef struct
{
    Can_HwHandleType CanObjectId;
    Can_ObjectType CanObjectType; //Recieve or Transmit

    Can_IdType     ID;
    Can_IdTypeType Can_IdType;/*Standard or extend ID*/

    /*Hardware Filter, only for Rx Object*/
    uint8 CanFilterIndex;
    uint32 CanFilterMaskRef;
    uint32 CanFilterCodeRef;
    Can_RxFifoAssignmentType CanRxFifoAssignment;

    /*Link to HRH/HTH which CanIf uses*/
    boolean CanHandleTypeIsFullCan; /* TRUE = FullCAN, FALSE = BasicCAN (SWS_Can_00426) */

    /* --- Trigger callback when transmit/receive complete (SWS_Can_00436) --- */
    boolean CanTriggerTransmitEnable;

} Can_HardwareObjectConfigType;

/**
 * @note SWS_Can_00355 - CanController container
 * @brief CAN CONTROLLER CONFIG
 */
typedef struct
{
    uint8 CanControllerId; // Logic ID of CAN Controller

    const Can_ControllerBaudrateConfigType* CanControllerBaudrateConfigPtr; // Array contains baudrateConfigs
    uint8 CanControllerBaudrateConfigId;
    uint8 CanControllerBaudrateConfigCount;

    /* Interrupt or Polling (SWS_Can_00296) */
    boolean CanBusOffProcessing;         
    boolean CanRxProcessing;
    boolean CanTxProcessing;
    boolean CanWakeupProcessing;
    boolean CanErrorProcessing;

    /*Can features*/
    boolean AutoBusOffRecovery;
    boolean AutoRetransmission;
 
    boolean CanWakeupSupport;             
    boolean CanControllerActivation;     /*Enable or Disable Init */   

    const Can_HardwareObjectConfigType *CanHardwareObjectPtr;
    uint16  CanHardwareObjectCount; 

} Can_ControllerConfigType;

/**
 * 
 */
typedef struct
{
    const Can_ControllerConfigType *CanConfigSetPtr;
    uint8   CanControllerCount;                  
} Can_ConfigType;

/**
 * 
 */
typedef struct
{
    boolean swMailboxIsBusy;
    PduIdType SwPduHandle;
    Can_HwHandleType HthUsed;
} Can_TxMailboxContextType;

#endif /* __CAN_TYPES_H__ */
