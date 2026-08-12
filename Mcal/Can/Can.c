#include "Can.h"
#include "stm32f407xxx_can.h"
#include "Mcu.h"
#include "Gpt.h"
#include "nvic.h"

static const Can_ConfigType *ConfigPtr = NULL_PTR;

CAN_Reg_TypeDef_t* CanControllerInstance[CAN_CONTROLLER_NUMBER] =
{
    CAN1,
    CAN2
};

Can_ControllerStateType CanControllerStatus[CAN_CONTROLLER_NUMBER] = {CAN_CS_UNINIT};

Can_TxMailboxContextType TxMailboxContext[CAN_CONTROLLER_NUMBER][CAN_TX_MAILBOX_NUMBER];

Can_ErrorType CanControllerError[CAN_CONTROLLER_NUMBER];

static IRQn_Type CanInterruptIrq[CAN_CONTROLLER_NUMBER][4] = 
{
    CAN1_TX_IRQn               ,     /* CAN1 TX Interrupt */
    CAN1_RX0_IRQn              ,     /* CAN1 RX0 Interrupt */
    CAN1_RX1_IRQn              ,     /* CAN1 RX1 Interrupt */
    CAN1_SCE_IRQn              ,     /* CAN1 SCE Interrupt */

    CAN2_TX_IRQn               ,     /* CAN2 TX Interrupt */
    CAN2_RX0_IRQn              ,     /* CAN2 RX0 Interrupt */
    CAN2_RX1_IRQn              ,     /* CAN2 RX1 Interrupt */
    CAN2_SCE_IRQn                    /* CAN2 SCE Interrupt */
};

/**
 * @brief can_lInitBaudRate : Configure BTR Register - SJW - TS1 - TS2
 * @param BaudRateConfig : point to where contains configuration values
 * @param ControllerId : ID of Instance cofigured
 */
static inline Std_ReturnType Can_lInitBaudRate(const Can_ControllerBaudrateConfigType* BaudRateConfig,
                                                                                 uint8 ControllerId)
{
    //Check input parameters
    if(BaudRateConfig == NULL_PTR || ControllerId >= CAN_CONTROLLER_NUMBER)
    {
        return E_NOT_OK;
    }

    CAN_Reg_TypeDef_t* Instance = CanControllerInstance[ControllerId];
    //Clear bit
    Instance->BTR &= ~(CAN_BTR_BRP_Msk | CAN_BTR_SJW_Msk | CAN_BTR_TS1_Msk | CAN_BTR_TS2_Msk);
    Instance->BTR |= (BaudRateConfig->CanControllerSyncJumpWidth - 1U) << CAN_BTR_SJW_Pos;
    Instance->BTR |= (BaudRateConfig->CanControllerProSeg + BaudRateConfig->CanControllerSeg1 - 1U)
                                                                                 << CAN_BTR_TS1_Pos;
    Instance->BTR |= (BaudRateConfig->CanControllerSeg2 - 1U) << CAN_BTR_TS2_Pos;
    Instance->BTR |= (BaudRateConfig->CanContrllerBrp - 1U) << CAN_BTR_BRP_Pos;

    return E_OK;
}

/**
 * 
 */
static inline Std_ReturnType Can_lInitHardwareObject(const Can_HardwareObjectConfigType* HwObjectConfig, uint8 CanControllerId)
{
    //Check input parameters
    if(HwObjectConfig == NULL_PTR || CanControllerId >= CAN_CONTROLLER_NUMBER)
    {
        return E_NOT_OK;
    }

    CAN_Reg_TypeDef_t* Instance = CanControllerInstance[CanControllerId];
    //Check condition to decide branch
    if(HwObjectConfig->CanObjectType == CAN_OBJECT_TYPE_TRANSMIT)
    {
        /*bxCan no need configure*/
    }
    else if(HwObjectConfig->CanObjectType == CAN_OBJECT_TYPE_RECEIVE)
    {
        //Enter filter Init mode
        Instance->FMR |= CAN_FMR_FINIT;
        //Select Mode
        Instance->FM1R &= ~(1 << HwObjectConfig->CanFilterIndex);//Select Mask Mode
        //32 bit-scale
        Instance->FS1R |= (1 << HwObjectConfig->CanFilterIndex);
        //Rx Fifo Assignment
        Instance->FFA1R |= (HwObjectConfig->CanRxFifoAssignment << HwObjectConfig->CanFilterIndex);
        //FilterId and Filter Mask
        Instance->sFilterRegister[HwObjectConfig->CanFilterIndex].FR1 = HwObjectConfig->CanFilterCodeRef << 21U;
        Instance->sFilterRegister[HwObjectConfig->CanFilterIndex].FR2 = HwObjectConfig->CanFilterMaskRef << 21U;
        
        //Activate corresponding Filter
        Instance->FA1R |= 1U << HwObjectConfig->CanFilterIndex;
        //Leave Filter Init Mode
        Instance->FMR &= ~CAN_FMR_FINIT;
    }

    return E_OK;
}

/**
 * @brief Can_lInitController
 * @param ControllerConfig: Pointer contain configuration Config:
 *                          + Baudrate Configuration
 *                          + Hardware Object Configuration
 *                          + Other fields
 */
static inline Std_ReturnType Can_lInitController(const Can_ControllerConfigType* ControllerConfig)
{
    //Get Instance from ControllerID
    CAN_Reg_TypeDef_t* Instance = CanControllerInstance[ControllerConfig->CanControllerId];

    //Enter Init Mode to configure
    Instance->MCR &= ~CAN_MCR_SLEEP; //Exit Sleep firstly
    Instance->MCR |=  CAN_MCR_INRQ;
    Gpt_StartTimer(GPT_CHANNEL_1,Gpt_MsToTicks(GPT_CHANNEL_1,CAN_MAX_TIMEOUT));
    while(!(Instance->MSR & CAN_MSR_INAK))
    {
        if(!Gpt_GetTimeRemaining(GPT_CHANNEL_1))
        {
            return E_NOT_OK;
        }
    }

    /*After entering Init Mode, config Baudrate*/
    for(uint8 i = 0 ; i < ControllerConfig->CanControllerBaudrateConfigCount ; i++)
    {
        if(ControllerConfig->CanControllerBaudrateConfigId == ControllerConfig->
                CanControllerBaudrateConfigPtr[i].CanControllerBaudRateConfigID)
        {
            Can_lInitBaudRate(&ControllerConfig->CanControllerBaudrateConfigPtr[i], ControllerConfig->CanControllerId);
            break;
        }
        
    }

    /*Config Hardware Object*/
    for(uint8 i = 0 ; i < ControllerConfig->CanHardwareObjectCount ; i++)
    {
        Can_lInitHardwareObject(&ControllerConfig->CanHardwareObjectPtr[i], ControllerConfig->CanControllerId);
    }

    /*Exit Init Mode*/
    Instance->MCR &= ~CAN_MCR_INRQ;
    Gpt_StartTimer(GPT_CHANNEL_1,Gpt_MsToTicks(GPT_CHANNEL_1,CAN_MAX_TIMEOUT));
    while(Instance->MSR & CAN_MSR_INAK)
    {
        if(Gpt_GetTimeRemaining(GPT_CHANNEL_1) == 0U)
        {
            return E_NOT_OK;
        }
    }

    /*Configure other features CAN */
    if(ControllerConfig->AutoBusOffRecovery)
    {
        Instance->MCR |= CAN_MCR_ABOM;
    }

    //AutoRetransmission
    if(!ControllerConfig->AutoRetransmission)
    {
        Instance->MCR |= CAN_MCR_NART;//This bit is set -> No AutoRestransmission, default : enable Retransmission
    }

    /*Configure Interrupt*/
    Nvic_EnableIRQ(CanInterruptIrq[ControllerConfig->CanControllerId][0]);
    Nvic_EnableIRQ(CanInterruptIrq[ControllerConfig->CanControllerId][1]);
    Nvic_EnableIRQ(CanInterruptIrq[ControllerConfig->CanControllerId][2]);
    Nvic_EnableIRQ(CanInterruptIrq[ControllerConfig->CanControllerId][3]);

    return E_OK;
}

/**
 * @brief Initializes the CAN driver.
 * Description: This function initializes the CAN driver by configuring the CAN controller(s) based on the
 * provided configuration structure. It sets up the necessary hardware resources, such as message buffers and interrupts,
 * to enable CAN communication. The configuration structure contains all the necessary parameters for initializing 
 * the CAN controller(s),
 * @param Config Pointer to the configuration structure for the CAN driver.
 *  This structure should be defined according to the specific requirements of the CAN controller being used and may include parameters such as baud rate, message buffer configurations, and interrupt settings.
 */
void Can_Init(const Can_ConfigType* Config)
{
    if(Config == NULL_PTR)
    {
        return;
    }
    //Assign pointer Config to ConfigPtr
    ConfigPtr = Config;

    for(uint8 i = 0 ; i < ConfigPtr->CanControllerCount ; i++)
    {
        //Check Controller Status 
        if(CanControllerStatus[ConfigPtr->CanConfigSetPtr[i].CanControllerId] != CAN_CS_UNINIT)
        {
            continue;
        }

        if(ConfigPtr->CanConfigSetPtr[i].CanControllerActivation)
        {
            Can_lInitController(&ConfigPtr->CanConfigSetPtr[i]);
            CanControllerStatus[ConfigPtr->CanConfigSetPtr[i].CanControllerId] = CAN_CS_STOPPED;
        }
    }
}

/**
 * @brief Sets the baud rate for a specific CAN controller.
 * @param Controller The identifier of the CAN controller for which the baud rate is to be set.
 * @param BaudRateConfigID The identifier of the baud rate configuration to be applied to the specified CAN controller.
 *  This ID should correspond to a valid baud rate configuration defined in the CAN driver's configuration structure.
 */
Std_ReturnType Can_SetBaudrate(uint8 Controller, uint16 BaudRateConfigID)
{
    //Check parameters and status
    if(Controller >= CAN_CONTROLLER_NUMBER || (CanControllerStatus[Controller] != CAN_CS_STOPPED))
    {
        return E_NOT_OK;
    }

    uint8 Count = ConfigPtr->CanConfigSetPtr[Controller].CanControllerBaudrateConfigCount;
    const Can_ControllerBaudrateConfigType* BaudrateConfig = NULL_PTR;

    if(Controller == CAN_CONTROLLER_ID1)
    {
        for(uint8 i = 0 ; i < Count ; i++)
        {
            if(BaudRateConfigID == CanControllerBaudrateConfigSet_CAN1[i].CanControllerBaudRateConfigID)
            {
                BaudrateConfig = &(CanControllerBaudrateConfigSet_CAN1[i]);
                break;
            }
        }

        Can_lInitBaudRate(BaudrateConfig,Controller);
        return E_OK;
    }
    else if(Controller == CAN_CONTROLLER_ID2)
    {
        for(uint8 i = 0 ; i < Count ; i++)
        {
            if(BaudRateConfigID == CanControllerBaudrateConfigSet_CAN2[i].CanControllerBaudRateConfigID)
            {
                BaudrateConfig = &(CanControllerBaudrateConfigSet_CAN2[i]);
                break;
            }
        }

        Can_lInitBaudRate(BaudrateConfig,Controller);
        return E_OK;
    }

    return E_NOT_OK;
}

/**
 * @brief Sets the operating mode of a specific CAN controller.
 * @param Controller The identifier of the CAN controller for which the operating mode is to be set
 * @param Transition The desired operating mode to transition the specified CAN controller to. 
 * This parameter should be of type Can_ControllerStateType and can take values such as 
 * CAN_CS_STARTED, CAN_CS_STOPPED, or CAN_CS_SLEEP, depending on the desired state of the CAN controller.
 */
Std_ReturnType Can_SetControllerMode(uint8 Controller, Can_ControllerStateType Transition)
{
    if ((Controller >= CAN_CONTROLLER_NUMBER) ||(CanControllerStatus[Controller] == CAN_CS_UNINIT))
    {
        return E_NOT_OK;
    }

    CAN_Reg_TypeDef_t *Instance = CanControllerInstance[Controller];

    Gpt_StartTimer(GPT_CHANNEL_1,Gpt_MsToTicks(GPT_CHANNEL_1, CAN_MAX_TIMEOUT));

    switch (Transition)
    {
        case CAN_CS_SLEEP:

            if (CanControllerStatus[Controller] == CAN_CS_STARTED)
            {
                /* STARTED -> SLEEP */
                Instance->MCR |= CAN_MCR_SLEEP;

                while (!(Instance->MSR & CAN_MSR_SLAK))
                {
                    if (Gpt_GetTimeRemaining(GPT_CHANNEL_1) == 0)
                    {
                        return E_NOT_OK;
                    }
                }

                CanControllerStatus[Controller] = CAN_CS_SLEEP;
                return E_OK;
            }

            else if (CanControllerStatus[Controller] == CAN_CS_STOPPED)
            {
                /* STOPPED -> SLEEP */

                Instance->MCR &= ~CAN_MCR_INRQ;
                Instance->MCR |= CAN_MCR_SLEEP;

                while ((Instance->MSR & CAN_MSR_INAK) || !(Instance->MSR & CAN_MSR_SLAK))
                {
                    if (Gpt_GetTimeRemaining(GPT_CHANNEL_1) == 0)
                    {
                        return E_NOT_OK;
                    }
                }

                CanControllerStatus[Controller] = CAN_CS_SLEEP;
                return E_OK;
            }

            break;


        case CAN_CS_STOPPED:

            if (CanControllerStatus[Controller] == CAN_CS_STARTED)
            {
                /* STARTED -> STOPPED */

                Instance->MCR |= CAN_MCR_INRQ;

                while (!(Instance->MSR & CAN_MSR_INAK))
                {
                    if (Gpt_GetTimeRemaining(GPT_CHANNEL_1) == 0)
                    {
                        return E_NOT_OK;
                    }
                }

                CanControllerStatus[Controller] = CAN_CS_STOPPED;
                return E_OK;
            }

            else if (CanControllerStatus[Controller] == CAN_CS_SLEEP)
            {
                /* SLEEP -> STOPPED */

                Instance->MCR &= ~CAN_MCR_SLEEP;
                Instance->MCR |= CAN_MCR_INRQ;

                while (!(Instance->MSR & CAN_MSR_INAK) || (Instance->MSR & CAN_MSR_SLAK))
                {
                    if (Gpt_GetTimeRemaining(GPT_CHANNEL_1) == 0)
                    {
                        return E_NOT_OK;
                    }
                }

                CanControllerStatus[Controller] = CAN_CS_STOPPED;
                return E_OK;
            }

            break;


        case CAN_CS_STARTED:

            if (CanControllerStatus[Controller] == CAN_CS_SLEEP)
            {
                /* SLEEP -> STARTED */

                Instance->MCR &= ~CAN_MCR_SLEEP;
                Instance->MCR &= ~CAN_MCR_INRQ;

                while ((Instance->MSR & CAN_MSR_INAK) || (Instance->MSR & CAN_MSR_SLAK))
                {
                    if (Gpt_GetTimeRemaining(GPT_CHANNEL_1) == 0)
                    {
                        return E_NOT_OK;
                    }
                }

                CanControllerStatus[Controller] = CAN_CS_STARTED;
                return E_OK;
            }

            else if (CanControllerStatus[Controller] == CAN_CS_STOPPED)
            {
                /* STOPPED -> STARTED */

                Instance->MCR &= ~CAN_MCR_INRQ;
                Instance->MCR &= ~CAN_MCR_SLEEP;

                while ((Instance->MSR & CAN_MSR_INAK) || (Instance->MSR & CAN_MSR_SLAK))
                {
                    if (Gpt_GetTimeRemaining(GPT_CHANNEL_1) == 0)
                    {
                        return E_NOT_OK;
                    }
                }

                CanControllerStatus[Controller] = CAN_CS_STARTED;
                return E_OK;
            }
            break;

        default:
            return E_NOT_OK;
            break;
    }

    return E_NOT_OK;
}

/**
 * @brief Can_GetControllerMode: Get status of Controller assign to ControllerModePtr
 */
Std_ReturnType Can_GetControllerMode(uint8 Controller, Can_ControllerStateType* ControllerModePtr)
{
    if(Controller >= CAN_CONTROLLER_NUMBER || ControllerModePtr == NULL_PTR || CanControllerStatus[Controller] == CAN_CS_UNINIT)
    {
        return E_NOT_OK;
    }

    *ControllerModePtr = CanControllerStatus[Controller];
    
    return E_OK;
}

/**
 * @brief Enables interrupts for a specific CAN controller.
 * @param Controller The identifier of the CAN controller for which to enable interrupts.
 */
void Can_EnableControllerInterrupts(uint8 Controller)
{
    if(Controller >= CAN_CONTROLLER_NUMBER)
    {
        return;
    }

    CAN_Reg_TypeDef_t* Instance = CanControllerInstance[Controller];

    const Can_ControllerConfigType* ControllerConfig = &ConfigPtr->CanConfigSetPtr[Controller];

    /*Tx Processing*/
    if(ControllerConfig->CanTxProcessing)
    {
        Instance->IER |= CAN_IER_TMEIE;
    }
    /*Rx Processing*/
    if(ControllerConfig->CanRxProcessing)
    {
        Instance->IER |= CAN_IER_FMPIE0;
        Instance->IER |= CAN_IER_FMPIE1;
    }
    /*Change Status and Error*/
    if(ControllerConfig->CanErrorProcessing)
    {
        Instance->IER |= (CAN_IER_EWGIE | CAN_IER_EPVIE | CAN_IER_BOFIE);
    }

    if(ControllerConfig->CanWakeupProcessing)
    {
        Instance->IER |= CAN_IER_WKUIE;
    }
}

/**
 * @brief Disables interrupts for a specific CAN controller.
 * @param Controller The identifier of the CAN controller for which to disable interrupts.
 */
void Can_DisableControllerInterrupts(uint8 Controller)
{
    if(Controller >= CAN_CONTROLLER_NUMBER)
    {
        return;
    }

    CanControllerInstance[Controller]->IER = 0;
}

/**
 * @brief: Check object is Hw Transmit or Recieve if Hth return E_OK otherwise E_NOT_OK
 * @param Can_HwHandleType
 * @param Controller : pointer contains ID of Controller which Hoh belong to
 */
static inline Std_ReturnType Can_IsHwTransmitObject(Can_HwHandleType Hoh)
{
    /*Browser configuration Arrays*/
    for(uint8 i = 0 ; i < ConfigPtr->CanControllerCount ; i++)
    {
        for(uint8 j = 0 ; j < ConfigPtr->CanConfigSetPtr[i].CanHardwareObjectCount ; j ++)
        {
            if(ConfigPtr->CanConfigSetPtr[i].CanHardwareObjectPtr[j].CanObjectId == Hoh)
            {
                if(ConfigPtr->CanConfigSetPtr[i].CanHardwareObjectPtr[j].CanObjectType == CAN_OBJECT_TYPE_TRANSMIT)
                {
                    return E_OK;
                }
            }
        }
    }
    return E_NOT_OK;
}

/**
 * @note Check Index of TxMailbox freeing
 */
static Std_ReturnType Can_lMailboxIsFree(CAN_Reg_TypeDef_t* Instance, uint8 MailboxIndex)
{
    if(Instance == NULL_PTR || MailboxIndex >= CAN_TX_MAILBOX_NUMBER)
    {
        return E_NOT_OK;
    }

    switch(MailboxIndex)
    {
        case CAN_TX_MAILBOX_0:

            if(Instance->TSR & CAN_TSR_TME0)
            {
                return E_OK;
            }
            return E_NOT_OK;

            break;

        case CAN_TX_MAILBOX_1:

            if(Instance->TSR & CAN_TSR_TME1)
            {
                return E_OK;
            }
            return E_NOT_OK;

            break;

        case CAN_TX_MAILBOX_2:

            if(Instance->TSR & CAN_TSR_TME2)
            {
                return E_OK;
            }
            return E_NOT_OK;

            break;
        
        default :
            return E_NOT_OK;
            break;
    }
}

/**
 * 
 */
static inline void Can_lWriteMailbox(CAN_Reg_TypeDef_t* Instance, uint8 Mailbox,const Can_PduType* PduInfo)
{
    if(Instance == NULL_PTR || PduInfo == NULL_PTR)
    {
        return;
    }
    //Setup ID
    if((PduInfo->id & 0xC0000000U) == 0U)
    {
        //00 - CAN message with Standard CAN ID
        Instance->sTxMailBox[Mailbox].TIR &= ~CAN_TIR_RTR;//always use Data Frame
        Instance->sTxMailBox[Mailbox].TIR &= ~CAN_TIR_IDE;//standard ID
        Instance->sTxMailBox[Mailbox].TIR &= ~CAN_TIR_EXID;//Clear [31:3] = 0
        Instance->sTxMailBox[Mailbox].TIR |= (PduInfo->id & 0x7FFU) << CAN_TIR_STID_Pos;

        Instance->sTxMailBox[Mailbox].TDTR &= ~CAN_TDTR_DLC;
        Instance->sTxMailBox[Mailbox].TDTR |= (PduInfo->length) << CAN_TDTR_DLC_Pos;

        //Setup Data
        Instance->sTxMailBox[Mailbox].TDLR = 0U;
        Instance->sTxMailBox[Mailbox].TDHR = 0U;

        for(uint8 i = 0 ; i < PduInfo->length ; i++)
        {
            if(i < 4U)
            {
                Instance->sTxMailBox[Mailbox].TDLR |= (PduInfo->sdu[i] << (8U*i));
            }
            else
            {
                Instance->sTxMailBox[Mailbox].TDHR |= (PduInfo->sdu[i] << (8U*(i - 4U)));
            }
        }
    }
    else if((PduInfo->id & 0xC0000000U) == 0x80000000U)
    {
        //10 - CAN message with Extended CAN ID
        Instance->sTxMailBox[Mailbox].TIR &= ~CAN_TIR_RTR;//always use Data Frame
        Instance->sTxMailBox[Mailbox].TIR |= CAN_TIR_IDE;//Extended ID
        Instance->sTxMailBox[Mailbox].TIR &= ~CAN_TIR_EXID;//Clear [31:3] = 0
        Instance->sTxMailBox[Mailbox].TIR |= (PduInfo->id & 0x1FFFFFFFU) << CAN_TIR_EXID_Pos;

        Instance->sTxMailBox[Mailbox].TDTR &= ~CAN_TDTR_DLC;
        Instance->sTxMailBox[Mailbox].TDTR |= (PduInfo->length) << CAN_TDTR_DLC_Pos;

        //Setup Data
        Instance->sTxMailBox[Mailbox].TDLR = 0U;
        Instance->sTxMailBox[Mailbox].TDHR = 0U;

        for(uint8 i = 0 ; i < PduInfo->length ; i++)
        {
            if(i < 4U)
            {
                Instance->sTxMailBox[Mailbox].TDLR |= (PduInfo->sdu[i] << (8U*i));
            }
            else
            {
                Instance->sTxMailBox[Mailbox].TDHR |= (PduInfo->sdu[i] << (8U*(i - 4U)));
            }
        }
    }
}

/**
 * @brief Transmits a CAN message using a specific CAN controller.
 * @param Hth The hardware transmit handle associated with the CAN controller to be used for transmission.
 * @param PduInfo Pointer to a structure containing the information of the CAN message to be transmitted,
 *  including the CAN identifier, data length, and data bytes.
 */
Std_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType* PduInfo)
{
    if (ConfigPtr == NULL_PTR || PduInfo == NULL_PTR)
    {
        return E_NOT_OK;
    }

    /*Check Hth have been configured & Hth is the hth? & retrieve ControllerID */
    if(Can_IsHwTransmitObject(Hth) != E_OK)
    {
        return E_NOT_OK;
    }

    uint8 Controller = (Hth & 0xC000U) >> 14U;

    /*Check status Controller*/
    if (CanControllerStatus[Controller] != CAN_CS_STARTED)
    {
        return E_NOT_OK;
    }

    CAN_Reg_TypeDef_t* Instance = CanControllerInstance[Controller];
    //Get Mailfox ID from Hth encryption
    uint8 MailboxIndex = (uint8)((Hth & 0x3000) >> 12U);

    if(Can_lMailboxIsFree(Instance,MailboxIndex) == E_NOT_OK)
    {
        return E_NOT_OK;
    }

    /*Save Context*/
    if(TxMailboxContext[Controller][MailboxIndex].swMailboxIsBusy)
    {
        return E_NOT_OK;
    }
    else
    {
        TxMailboxContext[Controller][MailboxIndex].swMailboxIsBusy = TRUE;
        TxMailboxContext[Controller][MailboxIndex].HthUsed = Hth;
        TxMailboxContext[Controller][MailboxIndex].SwPduHandle = PduInfo->swPduHandle;
    }

    Can_lWriteMailbox(Instance,MailboxIndex,PduInfo);
    Instance->sTxMailBox[MailboxIndex].TIR |= CAN_TIR_TXRQ;

    return E_OK;
}

/**
 * @brief Retrieves the current error state of a specific CAN controller.
 * @param Controller The identifier of the CAN controller for which to retrieve the error state.
 */
Std_ReturnType Can_GetControllerErrorState(uint8 ControllerID, Can_ErrorStateType* ErrorState)
{
    /*Check input parameters*/
    if(ControllerID >= CAN_CONTROLLER_NUMBER || ErrorState == NULL_PTR)
    {
        return E_NOT_OK;
    }

    /*Check Can Status*/
    if(CanControllerStatus[ControllerID] == CAN_CS_UNINIT)
    {
        return E_NOT_OK;
    }

    CAN_Reg_TypeDef_t* Instance = CanControllerInstance[ControllerID];

    if(Instance->ESR & CAN_ESR_BOFF)
    {
        /*Bus-off*/
        *ErrorState = CAN_ERRORSTATE_BUSOFF;
        return E_OK;
    }
    else if(Instance->ESR & CAN_ESR_EPVF)
    {
        /*Error Passive*/
        *ErrorState = CAN_ERRORSTATE_PASSIVE;
        return E_OK;
    }
    else
    {
        /*Error Active*/
        *ErrorState = CAN_ERRORSTATE_ACTIVE ;
        return E_OK;
    }

    return E_NOT_OK;
}