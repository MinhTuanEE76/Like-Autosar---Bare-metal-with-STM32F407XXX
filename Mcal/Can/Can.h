#ifndef __CAN_H
#define __CAN_H

#include "Can_PBcfg.h"

#define CAN_MAX_TIMEOUT 1000U    /*Ms*/


void Can_Init(const Can_ConfigType* Config);

void Can_GetVersionInfo(Std_VersionInfoType* versioninfo);

void Can_DeInt(void);

Std_ReturnType Can_SetBaudrate(uint8 Controller, uint16 BaudRateConfigID);

Std_ReturnType Can_SetControllerMode(uint8 Controller, Can_ControllerStateType Transition);

/**
 * 
 */
Std_ReturnType Can_GetControllerMode(uint8 Controller, Can_ControllerStateType* ControllerModePtr);

void Can_DisableControllerInterrupts(uint8 Controller);

/**
 * @brief Enables interrupts for a specific CAN controller.
 * @param Controller The identifier of the CAN controller for which to enable interrupts.
 */
void Can_EnableControllerInterrupts(uint8 Controller);

/**
 * @brief Checks if a specific CAN controller has woken up from sleep mode.
 * @param Controller The identifier of the CAN controller to check for wakeup status.
 */
Std_ReturnType Can_CheckWakeup(uint8 Controller);

Std_ReturnType Can_GetControllerErrorState(uint8 ControllerID, Can_ErrorStateType* ErrorState);

/**
 * @brief Retrieves the current state of a specific CAN controller.
 * @param Controller The identifier of the CAN controller for which to retrieve the current state.
 * Description: Return the Rx counter for a CAN controller. This function is used to monitor the 
 * health of the CAN communication by providing the number of reception errors that have occurred for 
 * the specified CAN controller. The Rx error counter is typically used in conjunction with the Tx error counter
 * to determine the overall error state of the CAN controller and to take appropriate actions, 
 * such as entering a bus-off state if the error count exceeds a certain threshold.
 */
Std_ReturnType Can_GetControllerRxErrorCounter(uint8 ControllerID, uint8* RxErrorCounter);

/**
 * @brief Retrieves the current transmission error counter for a specific CAN controller.
 * @param Controller The identifier of the CAN controller for which to retrieve the transmission error counter.
 * Description: Return the Tx counter for a CAN controller. This function is used to monitor the health of the 
 * CAN communication by providing the number of transmission errors that have occurred for the specified CAN controller. 
 * The Tx error counter is typically used in conjunction with the Rx error counter to determine the overall error state 
 * of the CAN controller and to take appropriate actions, such as entering a bus-off state if the error count exceeds a 
 * certain threshold.
 */
Std_ReturnType Can_GetControllerTxErrorCounter(uint8 ControllerID, uint8* TxErrorCounter);

/**
 * @brief Transmits a CAN message using a specific CAN controller.
 * @param Hth The hardware transmit handle associated with the CAN controller to be used for transmission.
 * @param PduInfo Pointer to a structure containing the information of the CAN message to be transmitted,
 *  including the CAN identifier, data length, and data bytes.
 */
Std_ReturnType Can_Write(Can_HwHandleType Hth, const Can_PduType* PduInfo);


#endif /*__CAN_H*/