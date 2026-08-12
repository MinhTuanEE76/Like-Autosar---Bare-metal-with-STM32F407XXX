#include "ScheM_Can.h"
#include "stm32f407xxx_can.h"

extern Can_ControllerStateType CanControllerStatus[CAN_CONTROLLER_NUMBER];

extern CAN_Reg_TypeDef_t* Can_ControllerInstance[CAN_CONTROLLER_NUMBER];


/*This 2-demention array is imported from Can.c use to read status and swPduHandle of specific Tx Mailbox*/
extern Can_TxMailboxContextType TxMailboxContext[CAN_CONTROLLER_NUMBER][CAN_TX_MAILBOX_NUMBER];


/**
 * @brief: This function performs the polling of TX confirmation when CAN_TX_PROCESSING is set
 * to POLLING
 */
void Can_MainFunction_Write(void)
{
    for(uint8 Controller = 0U ; Controller < CAN_CONTROLLER_NUMBER ; Controller++)
    {
        for(uint8 Mailbox = 0U ; Mailbox < CAN_TX_MAILBOX_NUMBER ; Mailbox++)
        {
            switch(Mailbox)
            {
                case CAN_TX_MAILBOX_0:

                    if(Can_ControllerInstance[Controller]->TSR & CAN_TSR_RQCP0)
                    {
                        if(Can_ControllerInstance[Controller]->TSR & CAN_TSR_TXOK0)
                        {
                            if(TxMailboxContext[Controller][Mailbox].swMailboxIsBusy == TRUE)
                            {
                                CanIf_TxConfirmation(TxMailboxContext[Controller][Mailbox].SwPduHandle);
                            }
                        }

                        /* Release Context */
                        TxMailboxContext[Controller][Mailbox].swMailboxIsBusy = FALSE;

                        /* Clear RQCP */
                        Can_ControllerInstance[Controller]->TSR |= CAN_TSR_RQCP0;
                    }

                    break;


                case CAN_TX_MAILBOX_1:

                    if(Can_ControllerInstance[Controller]->TSR & CAN_TSR_RQCP1)
                    {
                        if(Can_ControllerInstance[Controller]->TSR & CAN_TSR_TXOK1)
                        {
                            if(TxMailboxContext[Controller][Mailbox].swMailboxIsBusy == TRUE)
                            {
                                CanIf_TxConfirmation(TxMailboxContext[Controller][Mailbox].SwPduHandle);
                            }
                        }

                        /* Release Context */
                        TxMailboxContext[Controller][Mailbox].swMailboxIsBusy = FALSE;

                        /* Clear RQCP */
                        Can_ControllerInstance[Controller]->TSR |= CAN_TSR_RQCP1;
                    }

                    break;


                case CAN_TX_MAILBOX_2:

                    if(Can_ControllerInstance[Controller]->TSR & CAN_TSR_RQCP2)
                    {
                        if(Can_ControllerInstance[Controller]->TSR & CAN_TSR_TXOK2)
                        {
                            if(TxMailboxContext[Controller][Mailbox].swMailboxIsBusy == TRUE)
                            {
                                CanIf_TxConfirmation(TxMailboxContext[Controller][Mailbox].SwPduHandle);
                            }
                        }

                        /* Release Context */
                        TxMailboxContext[Controller][Mailbox].swMailboxIsBusy = FALSE;

                        /* Clear RQCP */
                        Can_ControllerInstance[Controller]->TSR |= CAN_TSR_RQCP2;
                    }

                    break;


                default:
                    break;
            }
        }
    }
}

