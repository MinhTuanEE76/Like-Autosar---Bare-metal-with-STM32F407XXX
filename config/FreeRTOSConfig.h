/*
 * FreeRTOSConfig.h
 *
 * Cấu hình FreeRTOS Kernel V11.x cho STM32F407 (ARM Cortex-M4F), chạy
 * bare-metal (không dùng HAL RTOS, không dùng CMSIS-RTOS wrapper).
 * Port sử dụng: GCC/ARM_CM4F (hoặc RVDS/ARM_CM4F, IAR/ARM_CM4F).
 *
 * File này được viết dựa trên cấu trúc của FreeRTOSConfig.h mẫu chính thức
 * do dự án FreeRTOS cung cấp, chỉ giữ lại và điền các thông số phù hợp với
 * một ứng dụng bare-metal chạy trên STM32F407 (single core, không TrustZone,
 * không MPU).
 *
 * SPDX-License-Identifier: MIT
 */

#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* Cần thiết để lấy __NVIC_PRIO_BITS và SystemCoreClock từ CMSIS/HAL.
 * Đổi thành "stm32f4xx.h" nếu project không dùng HAL mà dùng CMSIS trực tiếp. */
#include <stdint.h>
extern uint32_t SystemCoreClock;

/******************************************************************************/
/* Hardware description related definitions. **********************************/
/******************************************************************************/

/* STM32F407 chạy ở tần số tối đa 168MHz (HSE 8MHz + PLL). Nếu clock config
 * của bạn khác 168MHz, hãy sửa lại giá trị này hoặc dùng biến SystemCoreClock
 * (được SystemCoreClockUpdate() cập nhật) để luôn đồng bộ với clock thực tế. */
#define configCPU_CLOCK_HZ                         ( SystemCoreClock )

/* STM32F407 dùng SysTick chạy cùng tần số với AHB (HCLK), nên không cần định
 * nghĩa configSYSTICK_CLOCK_HZ. */
/*
 #define configSYSTICK_CLOCK_HZ                  [Platform specific]
 */

/******************************************************************************/
/* Scheduling behaviour related definitions. **********************************/
/******************************************************************************/

/* Tick 1ms, phù hợp cho hầu hết ứng dụng bare-metal trên STM32F407. */
#define configTICK_RATE_HZ                         ( ( TickType_t ) 1000 )

/* Dùng preemptive scheduling (chuẩn cho hệ thống real-time). */
#define configUSE_PREEMPTION                       1

/* Cho phép các task cùng priority được chia sẻ thời gian (round-robin) mỗi
 * tick. Đặt 0 nếu chỉ muốn chuyển task khi task đang chạy tự yield/blocked. */
#define configUSE_TIME_SLICING                     1

/* Cortex-M4 hỗ trợ CLZ, bật tối ưu chọn task kế tiếp bằng assembly. */
#define configUSE_PORT_OPTIMISED_TASK_SELECTION    1

/* Không dùng tickless idle (bare-metal thông thường không cần low-power). */
#define configUSE_TICKLESS_IDLE                    0

/* Số mức priority cho task: 0 (thấp nhất) .. (configMAX_PRIORITIES - 1). */
#define configMAX_PRIORITIES                       7

/* Kích thước stack Idle task, tính theo word (4 byte/word trên Cortex-M4). */
#define configMINIMAL_STACK_SIZE                   ( ( uint16_t ) 128 )

/* Độ dài tối đa tên task, bao gồm ký tự NULL. */
#define configMAX_TASK_NAME_LEN                    16

/* STM32F407 là vi điều khiển 32-bit, dùng TickType_t 32-bit là hợp lý và
 * tiết kiệm hơn 64-bit (tránh các phép toán 64-bit không nguyên tử trên
 * kiến trúc 32-bit). */
#define configTICK_TYPE_WIDTH_IN_BITS              TICK_TYPE_WIDTH_32_BITS

/* Idle task nhường CPU cho task khác cùng priority 0 nếu có. */
#define configIDLE_SHOULD_YIELD                    1

/* Số lượng chỉ số trong mảng task notification của mỗi task. */
#define configTASK_NOTIFICATION_ARRAY_ENTRIES      1

/* Kích thước queue registry, chỉ cần thiết khi dùng kernel-aware debugger. */
#define configQUEUE_REGISTRY_SIZE                  8

/* Không cần map tên hàm/kiểu dữ liệu cũ sang bản mới. */
#define configENABLE_BACKWARD_COMPATIBILITY        0

/* Không dùng thread local storage pointers. */
#define configNUM_THREAD_LOCAL_STORAGE_POINTERS    0

#define configUSE_MINI_LIST_ITEM                   1

/* Kiểu dữ liệu dùng cho tham số stack size của xTaskCreate(). */
#define configSTACK_DEPTH_TYPE                     uint16_t

/* Kiểu dữ liệu lưu độ dài message trong message buffer. */
#define configMESSAGE_BUFFER_LENGTH_TYPE           size_t

/* Không cần xóa bộ nhớ heap khi free (tiết kiệm CPU cho bare-metal). */
#define configHEAP_CLEAR_MEMORY_ON_FREE            0

#define configSTATS_BUFFER_MAX_LENGTH               0xFFFF

/* Không dùng newlib reentrant (không dùng newlib trong project). */
#define configUSE_NEWLIB_REENTRANT                 0

/******************************************************************************/
/* Software timer related definitions. ****************************************/
/******************************************************************************/

#define configUSE_TIMERS                1
#define configTIMER_TASK_PRIORITY       ( configMAX_PRIORITIES - 1 )
#define configTIMER_TASK_STACK_DEPTH    configMINIMAL_STACK_SIZE
#define configTIMER_QUEUE_LENGTH        10

/******************************************************************************/
/* Event Group related definitions. *******************************************/
/******************************************************************************/

#define configUSE_EVENT_GROUPS    1

/******************************************************************************/
/* Stream Buffer related definitions. *****************************************/
/******************************************************************************/

#define configUSE_STREAM_BUFFERS    1

/******************************************************************************/
/* Memory allocation related definitions. *************************************/
/******************************************************************************/

#define configSUPPORT_STATIC_ALLOCATION              0
#define configSUPPORT_DYNAMIC_ALLOCATION             1

/* STM32F407VG/ZG có 192KB RAM (128KB + 64KB CCM). 20KB heap là điểm khởi đầu
 * hợp lý cho FreeRTOS (dùng heap_4.c) — hãy chỉnh lại theo RAM thực tế và số
 * lượng task/queue của ứng dụng. Lưu ý CCM RAM (0x1000_0000) không có bus
 * kết nối DMA, không đặt heap FreeRTOS ở đó nếu dùng DMA với các đối tượng
 * RTOS. */
#define configTOTAL_HEAP_SIZE                        ( ( size_t ) ( 20 * 1024 ) )

#define configAPPLICATION_ALLOCATED_HEAP             0
#define configSTACK_ALLOCATION_FROM_SEPARATE_HEAP    0
#define configENABLE_HEAP_PROTECTOR                  0

/******************************************************************************/
/* Interrupt nesting behaviour configuration (ARM Cortex-M4F). *****************/
/******************************************************************************/

/* STM32F4xx dùng 4 bit cho NVIC priority (__NVIC_PRIO_BITS = 4 trong
 * stm32f4xx.h). Nếu core_cm4.h/stm32f4xx.h đã được include trước file này,
 * __NVIC_PRIO_BITS sẽ được định nghĩa sẵn; nếu không, mặc định về 4. */
#ifdef __NVIC_PRIO_BITS
    #define configPRIO_BITS    __NVIC_PRIO_BITS
#else
    #define configPRIO_BITS    4
#endif

/* Priority NVIC thấp nhất có thể (giá trị số càng lớn = priority càng thấp).
 * Với 4 bit priority, giá trị thấp nhất là 15 (0xF). */
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY          0xf

/* Priority (chưa dịch bit) cao nhất mà một ISR được phép gọi FreeRTOS API
 * (…FromISR). Phải >= 1 vì priority 0 luôn dành cho các ISR không được phép
 * gọi FreeRTOS API (interrupt cực nhanh/không che được). */
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY     5

/* configKERNEL_INTERRUPT_PRIORITY: priority của SysTick và PendSV — phải là
 * priority THẤP NHẤT trong hệ thống để không làm gián đoạn các ISR khác. */
#define configKERNEL_INTERRUPT_PRIORITY \
    ( configLIBRARY_LOWEST_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )

/* configMAX_SYSCALL_INTERRUPT_PRIORITY: các ISR có priority SỐ NHỎ HƠN (tức
 * priority cao hơn) giá trị này sẽ KHÔNG bao giờ bị FreeRTOS che (mask), do
 * đó các ISR đó tuyệt đối không được gọi bất kỳ hàm FreeRTOS ...FromISR()
 * nào. Chỉ những ISR có priority số lớn hơn hoặc bằng giá trị này (tức
 * priority thấp hơn hoặc bằng) mới được phép gọi FreeRTOS API. */
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    ( configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << ( 8 - configPRIO_BITS ) )

/* Tên khác của configMAX_SYSCALL_INTERRUPT_PRIORITY, một số port CM4F dùng
 * tên này thay vì tên ở trên — định nghĩa cả hai cho chắc chắn tương thích. */
#define configMAX_API_CALL_INTERRUPT_PRIORITY \
    configMAX_SYSCALL_INTERRUPT_PRIORITY

/* LƯU Ý QUAN TRỌNG: trong NVIC_SetPriority()/HAL_NVIC_SetPriority() của
 * STM32, mọi ISR gọi FreeRTOS API (SVC, PendSV, SysTick và các ISR dùng
 * ...FromISR) phải được cấu hình với "preempt priority" >= 5 (số càng lớn
 * càng thấp) khi configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY = 5, và NVIC
 * priority grouping phải để toàn bộ 4 bit cho preempt priority (tức gọi
 * NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4) hoặc
 * HAL_NVIC_SetPriorityGrouping(NVIC_PRIORITYGROUP_4) trước khi cấu hình bất
 * kỳ ngắt nào). */

/******************************************************************************/
/* Hook and callback function related definitions. ****************************/
/******************************************************************************/

#define configUSE_IDLE_HOOK                   0
#define configUSE_TICK_HOOK                   0
#define configUSE_MALLOC_FAILED_HOOK          1
#define configUSE_DAEMON_TASK_STARTUP_HOOK    0
#define configUSE_SB_COMPLETED_CALLBACK       0

/* Bật kiểm tra stack overflow (mode 2 - kiểm tra pattern cuối stack). Cần
 * cung cấp hàm vApplicationStackOverflowHook(TaskHandle_t, char *). */
#define configCHECK_FOR_STACK_OVERFLOW        2

/******************************************************************************/
/* Run time and task stats gathering related definitions. *********************/
/******************************************************************************/

#define configGENERATE_RUN_TIME_STATS           0
#define configUSE_TRACE_FACILITY                1
#define configUSE_STATS_FORMATTING_FUNCTIONS    0

/******************************************************************************/
/* Co-routine related definitions. ********************************************/
/******************************************************************************/

#define configUSE_CO_ROUTINES              0
#define configMAX_CO_ROUTINE_PRIORITIES    1

/******************************************************************************/
/* Debugging assistance. ******************************************************/
/******************************************************************************/



extern void vAssertCalled( const char * pcFile, unsigned long ulLine );

/* *INDENT-OFF* */
#define configASSERT( x )    \
    if( ( x ) == 0 )         \
    {                        \
        vAssertCalled( __FILE__, __LINE__ ); \
    }
/* *INDENT-ON* */

/******************************************************************************/
/* SMP / TrustZone / MPU related definitions. **********************************/
/*                                                                             */
/* Ứng dụng bare-metal đơn nhân trên STM32F407 (Cortex-M4F, không TrustZone,  */
/* không MPU) nên các nhóm cấu hình sau KHÔNG được định nghĩa và sẽ giữ giá   */
/* trị mặc định của kernel: configNUMBER_OF_CORES (mặc định 1),              */
/* configENABLE_MPU, configENABLE_TRUSTZONE, configENABLE_FPU (port          */
/* ARM_CM4F đã tự động dùng FPU), configRUN_MULTIPLE_PRIORITIES,             */
/* configUSE_CORE_AFFINITY, v.v. Không cần khai báo lại ở đây.               */
/******************************************************************************/

/******************************************************************************/
/* Definitions that include or exclude functionality. *************************/
/******************************************************************************/

#define configUSE_TASK_NOTIFICATIONS           1
#define configUSE_MUTEXES                      1
#define configUSE_RECURSIVE_MUTEXES            1
#define configUSE_COUNTING_SEMAPHORES          1
#define configUSE_QUEUE_SETS                   0
#define configUSE_APPLICATION_TASK_TAG         0
#define configUSE_POSIX_ERRNO                  0

/* Set các hằng INCLUDE_* để bật/tắt API tương ứng. Hầu hết linker sẽ tự loại
 * bỏ hàm không dùng tới dù hằng số vẫn = 1. */
#define INCLUDE_vTaskPrioritySet               1
#define INCLUDE_uxTaskPriorityGet              1
#define INCLUDE_vTaskDelete                    1
#define INCLUDE_vTaskSuspend                   1
#define INCLUDE_xTaskDelayUntil                1
#define INCLUDE_vTaskDelay                     1
#define INCLUDE_xTaskGetSchedulerState         1
#define INCLUDE_xTaskGetCurrentTaskHandle      1
#define INCLUDE_uxTaskGetStackHighWaterMark    1
#define INCLUDE_xTaskGetIdleTaskHandle         0
#define INCLUDE_eTaskGetState                  1
#define INCLUDE_xTimerPendFunctionCall         1
#define INCLUDE_xTaskAbortDelay                0
#define INCLUDE_xTaskGetHandle                 0
#define INCLUDE_xTaskResumeFromISR             1

/******************************************************************************/
/* Ánh xạ handler ngắt của FreeRTOS sang tên vector ngắt CMSIS/STM32.        */
/* Đặt trong file này để đảm bảo startup_stm32f407xx.s (bảng vector ngắt     */
/* CMSIS chuẩn) gọi đúng các hàm do port FreeRTOS cung cấp.                  */
/******************************************************************************/

#define vPortSVCHandler       SVC_Handler
#define xPortPendSVHandler    PendSV_Handler
#define xPortSysTickHandler   SysTick_Handler

#endif /* FREERTOS_CONFIG_H */