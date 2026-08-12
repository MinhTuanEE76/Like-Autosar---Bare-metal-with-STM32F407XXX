# CAN Driver

Version : 1.0.0

Author : Nguyen Minh Tuan

Target MCU : STM32F407VE

Standard : AUTOSAR Classic MCAL (Simplified)

---

# 1. Overview

## Purpose

The CAN module provides a hardware abstraction layer for the STM32F407
bxCAN peripheral. It allows upper software layers to initialize the CAN
controller, configure baud rate, transmit and receive CAN frames,
configure filters, and manage interrupts without accessing hardware
registers directly.

---

# 2. Features

- CAN Initialization
- Controller Start / Stop
- Baudrate Configuration
- Transmission
- Reception
- Interrupt Support
- Acceptance Filter
- Mailbox Management
- Error Detection
- AUTOSAR-like API

---

# 3. Folder Structure

Mcal/
└── Can/
    ├── Can.c
    ├── Can.h
    ├── Can_Internal.h
    ├── Can_Cfg.h
    ├── Can_PBcfg.c
    ├── Can_PBcfg.h
    ├── Can_GeneralTypes.h
    └── ScheM_Can.c

## Can_GeneralTypes.h
- Contains general type definitions for the CAN driver, such as enums and structs.

## Data Types

This section describes all public data types defined in `Can_GeneralTypes.h`.

| Type | Category | Fields / Values | Description |
|------|----------|-----------------|-------------|
| `Can_IdType` | `typedef uint32_t` | N/A | Represents a CAN Identifier. The two most significant bits encode the frame format: **00** = Standard CAN, **01** = Standard CAN FD, **10** = Extended CAN, **11** = Extended CAN FD. |
| `Can_HwHandleType` | `typedef uint32_t` | N/A | Represents a hardware object handle (HTH or HRH). Used by upper layers to identify a configured CAN Hardware Object. |
| `Can_ErrorStateType` | `enum` | `CAN_ERRORSTATE_ACTIVE`<br>`CAN_ERRORSTATE_PASSIVE`<br>`CAN_ERRORSTATE_BUSOFF` | Represents the current error state of a CAN controller according to the CAN protocol. |
| `Can_ControllerStateType` | `enum` | `CAN_CS_UNINIT`<br>`CAN_CS_STARTED`<br>`CAN_CS_STOPPED`<br>`CAN_CS_SLEEP` | Represents the operating state of a CAN controller. |
| `Can_HohType` | `enum` | `CAN_HOH_RECEIVE`<br>`CAN_HOH_TRANSMIT` | Specifies whether a Hardware Object is configured as a Receive Object (HRH) or a Transmit Object (HTH). |
| `Can_ErrorType` | `enum` | `CAN_ERROR_BIT_MONITORING1`<br>`CAN_ERROR_BIT_MONITORING2`<br>`CAN_ERROR_BIT`<br>`CAN_ERROR_CHECK_ACK_FAILED`<br>`CAN_ERROR_ACK_DELIMITER`<br>`CAN_ERROR_ARBITRATION_LOST`<br>`CAN_ERROR_OVERLOAD`<br>`CAN_ERROR_CHECK_FORM_FAILED`<br>`CAN_ERROR_CHECK_STUFFING_FAILED`<br>`CAN_ERROR_CHECK_CRC_FAILED`<br>`CAN_ERROR_BUS_LOCK` | Represents different CAN protocol errors that may occur during transmission or reception. |
| `Can_PduType` | `struct` | `swPduHandle`<br>`length`<br>`id`<br>`sdu` | Represents a CAN Protocol Data Unit (PDU). It contains the CAN identifier, payload length, payload pointer, and upper-layer PDU handle. |
| `Can_HwType` | `struct` | `CanId`<br>`Hoh`<br>`ControllerId` | Represents hardware-related information associated with a received or transmitted CAN frame. |
| `Can_TimeStampType` | `struct` | `seconds`<br>`nanoseconds` | Represents a timestamp associated with a CAN frame. |

### Can_PduType

| Field | Type | Description |
|--------|------|-------------|
| `swPduHandle` | `PduIdType` | Upper-layer PDU handle used for Tx confirmation and Rx indication. |
| `length` | `uint8` | Number of valid data bytes contained in the payload (0–8 for Classical CAN). |
| `id` | `Can_IdType` | CAN Identifier. The upper two bits encode Standard/Extended ID and CAN/CAN FD frame type. |
| `sdu` | `uint8 *` | Pointer to the payload buffer. |

---

### Can_HwType

| Field | Type | Description |
|--------|------|-------------|
| `CanId` | `Can_IdType` | Received or transmitted CAN Identifier. |
| `Hoh` | `Can_HwHandleType` | Hardware Object Handle (HRH or HTH). |
| `ControllerId` | `uint8` | CAN Controller associated with the Hardware Object. |

---

### Can_TimeStampType

| Field | Type | Description |
|--------|------|-------------|
| `seconds` | `uint32_t` | Whole seconds part of the timestamp. |
| `nanoseconds` | `uint32_t` | Fractional part of the timestamp in nanoseconds. |

# Configuration Data Types

This section describes all public configuration data types defined in `Can_Cfg.h`.

| Type | Category | Fields / Values | Description |
|------|----------|-----------------|-------------|
| `Can_InterruptMaskType` | `typedef uint32_t` | N/A | Bitmask type used to represent one or more CAN interrupt sources. |
| `Can_BaudrateConfigType` | `struct` | `BaudrateConfigID`<br>`Prescaler`<br>`SJW`<br>`BS1`<br>`BS2` | Describes one CAN baudrate configuration. It contains all bit timing parameters required to configure the CAN Bit Timing Register (BTR). |
| `Can_ControllerConfigType` | `struct` | `ControllerId`<br>`BaudrateConfig`<br>`NumBaudrates`<br>`WakeupSupport` | Describes the configuration of one CAN controller instance. |
| `Can_FilterModeType` | `enum` | `CAN_FILTER_MODE_MASK`<br>`CAN_FILTER_MODE_LIST` | Specifies the filter operating mode. |
| `Can_FilterScaleType` | `enum` | `CAN_FILTER_SCALE_16BIT`<br>`CAN_FILTER_SCALE_32BIT` | Specifies the filter register width. |
| `Can_RxFifoType` | `enum` | `CAN_RX_FIFO0`<br>`CAN_RX_FIFO1` | Specifies which receive FIFO is assigned to a filter bank. |
| `Can_FilterConfigType` | `struct` | `FilterEnable`<br>`FilterBank`<br>`FilterMode`<br>`FilterScale`<br>`FilterId`<br>`FilterMask`<br>`FifoAssignment` | Describes one acceptance filter configuration. |
| `Can_HardwareObjectConfigType` | `struct` | `HohId`<br>`ControllerId`<br>`ObjectType`<br>`FilterConfig` | Describes one configured Hardware Object (HTH or HRH). |
| `Can_HohLookupType` | `struct` | `HohId`<br>`ControllerId`<br>`ObjectType` | Lookup table entry used to map an AUTOSAR Hardware Object Handle (HOH) to a physical CAN controller. |
| `Can_ConfigType` | `struct` | `ControllerConfigs`<br>`NumControllers`<br>`HohConfigs`<br>`NumHohs` | Root configuration container passed to `Can_Init()`. |
| `Can_TxMailboxContextType` | `struct` | `Busy`<br>`SwPduHandle` | Stores runtime context information associated with a transmit mailbox. |
| `Can_ProcessingType` | `enum` | `CAN_PROCESSING_POLLING`<br>`CAN_PROCESSING_INTERRUPT` | Specifies whether an event is processed using polling or interrupts. |
| `Can_ControllerConfigInterruptType` | `struct` | `Rx0Processing`<br>`Rx1Processing`<br>`TxProcessing`<br>`StatusChangeErrorInterrupt` | Defines how each controller event is processed (polling or interrupt). |

### Can_BaudrateConfigType

| Field | Type | Description |
|--------|------|-------------|
| `BaudrateConfigID` | `uint16` | Symbolic identifier of the baudrate configuration. |
| `Prescaler` | `uint16` | Baudrate prescaler (BRP). |
| `SJW` | `uint8` | Synchronization Jump Width (SJW). |
| `BS1` | `uint8` | Bit Segment 1 (Time Segment 1). |
| `BS2` | `uint8` | Bit Segment 2 (Time Segment 2). |

---

### Can_ControllerConfigType

| Field | Type | Description |
|--------|------|-------------|
| `ControllerId` | `uint8` | Physical CAN controller identifier. |
| `BaudrateConfig` | `const Can_BaudrateConfigType *` | Pointer to the list of supported baudrate configurations. |
| `NumBaudrates` | `uint8` | Number of baudrate configurations available. |
| `WakeupSupport` | `boolean` | Indicates whether controller wake-up is supported. |

---

### Can_FilterConfigType

| Field | Type | Description |
|--------|------|-------------|
| `FilterEnable` | `boolean` | Enables or disables this filter configuration. |
| `FilterBank` | `uint8` | Filter bank number. |
| `FilterMode` | `Can_FilterModeType` | Mask mode or List mode. |
| `FilterScale` | `Can_FilterScaleType` | 16-bit or 32-bit filter format. |
| `FilterId` | `uint32_t` | Filter Identifier value. |
| `FilterMask` | `uint32_t` | Filter Mask value. |
| `FifoAssignment` | `Can_RxFifoType` | Receive FIFO assigned to this filter. |

---

### Can_HardwareObjectConfigType

| Field | Type | Description |
|--------|------|-------------|
| `HohId` | `Can_HwHandleType` | Hardware Object Handle (AUTOSAR HOH). |
| `ControllerId` | `uint8` | CAN controller associated with the Hardware Object. |
| `ObjectType` | `Can_HohType` | Indicates whether this object is HRH or HTH. |
| `FilterConfig` | `const Can_FilterConfigType *` | Pointer to filter configuration (used by HRH). |

---

### Can_HohLookupType

| Field | Type | Description |
|--------|------|-------------|
| `HohId` | `Can_HwHandleType` | Hardware Object Handle. |
| `ControllerId` | `uint8` | Associated CAN controller. |
| `ObjectType` | `Can_HohType` | Hardware Object type (HTH or HRH). |

---

### Can_ConfigType

| Field | Type | Description |
|--------|------|-------------|
| `ControllerConfigs` | `const Can_ControllerConfigType *` | Pointer to controller configuration table. |
| `NumControllers` | `uint8` | Number of configured CAN controllers. |
| `HohConfigs` | `const Can_HardwareObjectConfigType *` | Pointer to Hardware Object configuration table. |
| `NumHohs` | `uint16` | Number of configured Hardware Objects. |

---

### Can_TxMailboxContextType

| Field | Type | Description |
|--------|------|-------------|
| `Busy` | `boolean` | Indicates whether the transmit mailbox is currently occupied. |
| `SwPduHandle` | `PduIdType` | Software PDU handle associated with the pending transmission. |

---

### Can_ControllerConfigInterruptType

| Field | Type | Description |
|--------|------|-------------|
| `Rx0Processing` | `Can_ProcessingType` | Processing method for RX FIFO0 events. |
| `Rx1Processing` | `Can_ProcessingType` | Processing method for RX FIFO1 events. |
| `TxProcessing` | `Can_ProcessingType` | Processing method for transmit events. |
| `StatusChangeErrorInterrupt` | `Can_ProcessingType` | Processing method for status change and error events. |

---

# 4. Software Architecture

Application
      │
      ▼
Can API
      │
      ▼
CAN Driver
      │
      ▼
STM32 bxCAN Registers

---

# 5. Driver Architecture

## Public API
The following table summarizes all public APIs provided by the CAN Driver.

| API | Description | Parameters | Return |
|-----|-------------|------------|--------|
| `Can_Init()` | Initializes the CAN Driver and all configured CAN controllers. | `Config` | `void` |
| `Can_SetControllerMode()` | Changes the operating mode of a CAN controller. | `Controller`, `Transition` | `Std_ReturnType` |
| `Can_Write()` | Transmits a CAN frame using the specified Hardware Transmit Handle (HTH). | `Hth`, `PduInfo` | `Std_ReturnType` |
| `Can_MainFunction_Write()` | Polls transmit mailboxes when polling mode is configured. | None | `void` |
| `Can_MainFunction_Read()` | Polls receive FIFOs when polling mode is configured. | None | `void` |
| `Can_EnableControllerInterrupts()` | Enables CAN controller interrupts according to the configuration. | `Controller` | `void` |
| `Can_DisableControllerInterrupts()` | Disables CAN controller interrupts. | `Controller` | `void` |
| `Can_SetBaudrate()` | Selects one of the configured baudrates for a controller. | `Controller`, `BaudrateConfigID` | `Std_ReturnType` |

## Local APIs

The following internal APIs are only used inside the CAN Driver implementation.

| API | Description |
|------|-------------|
| `Can_lInitController()` | Initializes all configured CAN controllers. |
| `Can_Hw_InitController()` | Performs hardware initialization of one CAN controller. |
| `Can_lInitHardwareObject()` | Initializes all configured Hardware Objects (HRH/HTH). |
| `Can_Hw_InitHwObject()` | Configures one Hardware Object. |
| `Can_lHwInitHrh()` | Configures one Receive Hardware Object (HRH). |
| `Can_lHwInitHth()` | Configures one Transmit Hardware Object (HTH). |
| `Can_lFindController()` | Finds a controller configuration by ControllerId. |
| `Can_lFindHardwareObject()` | Finds a Hardware Object configuration by HOH. |
| `Can_lGetFreeMailbox()` | Searches for an available transmit mailbox. |
| `Can_lCopyToMailbox()` | Copies PDU data into the CAN transmit mailbox registers. |

---

# 6. Initialization Flow

![Can Driver Initialization Flow](./docs/can_init_flow.svg)



---

# 7. Configuration

## Controller Configuration

```text
Can_ConfigType
│
├── ControllerConfigs[]
│   ├── ControllerId
│   ├── BaudrateConfig[]
│   │   ├── BaudrateConfigID
│   │   ├── Prescaler
│   │   ├── SJW
│   │   ├── BS1
│   │   └── BS2
│   ├── NumBaudrates
│   └── WakeupSupport
│
├── NumControllers
│
├── HohConfigs[]
│   ├── HohId
│   ├── ControllerId
│   ├── ObjectType
│   └── FilterConfig
│       ├── FilterEnable
│       ├── FilterBank
│       ├── FilterMode
│       ├── FilterScale
│       ├── FilterId
│       ├── FilterMask
│       └── FifoAssignment
│
└── NumHohs
```

### Description

- **ControllerConfigs[]** : List of configured CAN controllers.
- **BaudrateConfig[]** : Supported baudrate configurations.
- **HohConfigs[]** : List of configured Hardware Objects.
- **FilterConfig** : Acceptance filter configuration.

| Parameter | Description |
|------------|-------------|
| Baudrate | 500 kbps |
| SJW | 1 tq |
| BS1 | 13 tq |
| BS2 | 2 tq |

## Filter Configuration

```text
Can_Init(Config)
│
├── Check Config Pointer
│
├── Save Configuration Pointer
│
├── Can_lInitController()
│   │
│   ├── For each Controller
│   │   │
│   │   └── Can_Hw_InitController()
│   │       │
│   │       ├── Enter Initialization Mode
│   │       ├── Configure Bit Timing
│   │       ├── Leave Initialization Mode
│   │       └── Controller Ready
│   │
│   └── End For
│
├── Can_lInitHardwareObject()
│   │
│   ├── For each Hardware Object
│   │   │
│   │   ├── ObjectType == HTH ?
│   │   │       │
│   │   │       └── Can_lHwInitHth()
│   │   │             (No hardware configuration)
│   │   │
│   │   └── ObjectType == HRH ?
│   │           │
│   │           └── Can_lHwInitHrh()
│   │               │
│   │               ├── Enter Filter Initialization
│   │               ├── Disable Filter Bank
│   │               ├── Configure Filter Mode
│   │               ├── Configure Filter Scale
│   │               ├── Configure FIFO Assignment
│   │               ├── Configure Filter ID
│   │               ├── Configure Filter Mask
│   │               ├── Enable Filter Bank
│   │               └── Leave Filter Initialization
│   │
│   └── End For
│
└── Driver State = CAN_READY
---
```

# 8. State Machine

UNINIT

↓

STOPPED

↓

STARTED

↓

SLEEP

↓

STOPPED
---

# 9. API Description

## Can_Write()
![Can_Write() Flow](./docs/Can_Write_Flow.svg)

### Description



Transmit one CAN frame.

### Parameters

...

### Return

CAN_OK

CAN_BUSY

CAN_NOT_OK

---

## Can_Init()

### Description

Initialize CAN Driver.

### Parameters

| Name | Direction | Description |
|------|-----------|-------------|
| Config | IN | Driver configuration |

### Return

void

### Call Sequence

Port_Init()

↓

Mcu_Init()

↓

Can_Init()

---



## Important Variables and Types

The following variables and data types are frequently used by the `Can_Write()` API.

| Name | Type | Description |
|------|------|-------------|
| `Hth` | `Can_HwHandleType` | Hardware Transmit Handle used to identify the configured transmit Hardware Object (HTH). |
| `PduInfo` | `const Can_PduType *` | Pointer to the CAN Protocol Data Unit (PDU) containing the identifier, payload length, and data buffer. |
| `HohConfig` | `const Can_HardwareObjectConfigType *` | Pointer to the Hardware Object configuration corresponding to the specified HTH. |
| `ControllerConfig` | `const Can_ControllerConfigType *` | Pointer to the CAN controller configuration associated with the selected Hardware Object. |
| `Controller` | `CAN_TypeDef *` | Pointer to the STM32 bxCAN peripheral registers (e.g., CAN1 or CAN2). |
| `Mailbox` | `uint8` | Index of the selected transmit mailbox. |
| `MailboxContext` | `Can_TxMailboxContextType *` | Runtime context of the selected transmit mailbox. Stores mailbox status and software PDU handle. |
| `TIR`, `TDTR`, `TDLR`, `TDHR` | CAN Register | CAN transmit mailbox registers used to configure Identifier, DLC, and payload before transmission. |
| `SwPduHandle` | `PduIdType` | Software PDU handle saved for later Tx Confirmation. |
| `RetVal` | `Std_ReturnType` | Return value indicating whether the transmission request was accepted. |



- Ta dùng Can_TxMailboxContextType Can_TxMailboxContext[CAN_NUMBER_CONTROLLERS][CAN_NUMBER_TX_MAILBOXES];
để lưu trạng thái của từng mailbox, tránh việc gửi trùng lặp khi mailbox đang bận.

| Type | Field | Description |
|------|-------|-------------|
| `boolean` | `Busy` | Indicates whether the transmit mailbox is currently occupied. |
| `PduIdType` | `SwPduHandle` | Software PDU handle associated with the pending transmission. |
# 10. Interrupt Handling

TX Mailbox Interrupt

↓

ISR

↓

Clear Flag

↓

Notify Upper Layer

---

RX FIFO Interrupt

↓

Read FIFO

↓

Store Message

↓

Notify Application

---

# 11. Register Usage

| Register | Purpose |
|-----------|---------|
| MCR | Enter Initialization |
| MSR | Controller Status |
| BTR | Bit Timing |
| TSR | TX Status |
| RF0R | RX FIFO0 |
| RF1R | RX FIFO1 |
| ESR | Error Status |
| FMR | Filter Mode |
| FM1R | Filter Configuration |

---

# 12. Error Handling

Driver detects:

- Mailbox Full
- Bus Off
- Error Passive
- Error Warning
- Invalid Controller
- Invalid Configuration

---

# 13. Limitations

Current version supports

✔ STM32F407 bxCAN

✔ Standard CAN

Future versions

□ CAN FD

□ TTCAN

□ Multiple Controllers

---

# 14. Future Improvements

- DMA Support

- Timestamp

- Loopback Mode

- Silent Mode

- Automatic Bus Recovery

---

# 15. References

AUTOSAR SWS CANDriver

STM32F407 Reference Manual

ISO 11898-1