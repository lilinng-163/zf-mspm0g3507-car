/*
 * FreeRTOS Kernel V11.2.0
 * Customized for MSPM0G3507 @ 80MHz (SYSPLL from SYSOSC 32MHz)
 *
 * This file overrides the SDK FreeRTOSConfig.h.
 * Include this BEFORE <FreeRTOS.h> in every source file.
 */
#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#define configENABLE_MPU                                   0

#define configCPU_CLOCK_HZ                                 ( ( unsigned long ) 80000000 )
#define configTICK_RATE_HZ                                 1000
#define configUSE_PREEMPTION                               1
#define configUSE_TIME_SLICING                             0
#define configUSE_PORT_OPTIMISED_TASK_SELECTION            0
#define configUSE_TICKLESS_IDLE                            1
#define configMAX_PRIORITIES                               10UL
#define configMINIMAL_STACK_SIZE                           ((unsigned short) 128)
#define configMAX_TASK_NAME_LEN                            16
#define configTICK_TYPE_WIDTH_IN_BITS                      TICK_TYPE_WIDTH_32_BITS
#define configIDLE_SHOULD_YIELD                            0
#define configTASK_NOTIFICATION_ARRAY_ENTRIES              1
#define configQUEUE_REGISTRY_SIZE                          0
#define configENABLE_BACKWARD_COMPATIBILITY                0
#define configUSE_MINI_LIST_ITEM                           1
#define configSTACK_DEPTH_TYPE                             size_t
#define configMESSAGE_BUFFER_LENGTH_TYPE                   size_t
#define configHEAP_CLEAR_MEMORY_ON_FREE                    1
#define configSTATS_BUFFER_MAX_LENGTH                      0xFFFF

#if defined(__TI_COMPILER_VERSION__) || defined(__ti_version__)
	#include <ti/posix/freertos/PTLS.h>
	#define traceTASK_DELETE(pxTCB) PTLS_taskDeleteHook(pxTCB)
#elif defined(__IAR_SYSTEMS_ICC__)
	#ifndef __IAR_SYSTEMS_ASM__
		#include <ti/posix/freertos/Mtx.h>
		#define traceTASK_DELETE(pxTCB) Mtx_taskDeleteHook(pxTCB)
	#endif
#endif

#if defined(__TI_COMPILER_VERSION__) || defined(__ti_version__) || \
    defined(__IAR_SYSTEMS_ICC__) || defined(__ARMCC_VERSION)
	#define configNUM_THREAD_LOCAL_STORAGE_POINTERS         2
	#if defined(__TI_COMPILER_VERSION__) || defined(__ti_version__)
		#define PTLS_TLS_INDEX                             0
	#elif defined(__IAR_SYSTEMS_ICC__)
		#define MTX_TLS_INDEX                              0
	#endif
	#define NDK_TLS_INDEX                                  1
#elif defined(__GNUC__)
	#define configNUM_THREAD_LOCAL_STORAGE_POINTERS         1
	#define NDK_TLS_INDEX                                  0
	#define configUSE_NEWLIB_REENTRANT                      1
#endif

#define configUSE_TIMERS                                    1
#define configTIMER_TASK_PRIORITY                           ( configMAX_PRIORITIES - 1 )
#define configTIMER_TASK_STACK_DEPTH                        configMINIMAL_STACK_SIZE
#define configTIMER_QUEUE_LENGTH                            10

#define configUSE_EVENT_GROUPS                              1
#define configUSE_STREAM_BUFFERS                            1

#define configSUPPORT_STATIC_ALLOCATION                     1
#define configSUPPORT_DYNAMIC_ALLOCATION                    1
#define configTOTAL_HEAP_SIZE                               ((size_t)(22 * 1024))
#define configAPPLICATION_ALLOCATED_HEAP                    0
#define configSTACK_ALLOCATION_FROM_SEPARATE_HEAP           0
#define configENABLE_HEAP_PROTECTOR                         0

#ifdef __NVIC_PRIO_BITS
#define configPRIO_BITS                                    __NVIC_PRIO_BITS
#else
#define configPRIO_BITS                                    2
#endif

#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY             0x03
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY        1
#define configKERNEL_INTERRUPT_PRIORITY \
    (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

#define configUSE_IDLE_HOOK                                 0
#define configUSE_TICK_HOOK                                 0
#define configUSE_MALLOC_FAILED_HOOK                        0
#define configUSE_DAEMON_TASK_STARTUP_HOOK                  0
#define configUSE_SB_COMPLETED_CALLBACK                     0
#define configCHECK_FOR_STACK_OVERFLOW                      2

#define configIDLE_TASK_STACK_DEPTH                         (configMINIMAL_STACK_SIZE)
#define configPOSIX_STACK_SIZE                              ((unsigned short) 256)

#define configGENERATE_RUN_TIME_STATS                       0
#define configUSE_TRACE_FACILITY                            1
#define configUSE_STATS_FORMATTING_FUNCTIONS                0
#define configEXPECTED_IDLE_TIME_BEFORE_SLEEP               2

#define configUSE_CO_ROUTINES                               0
#define configMAX_CO_ROUTINE_PRIORITIES                     1

#define configASSERT( x )                                   \
    if( ( x ) == 0 )                                        \
    {                                                       \
        taskDISABLE_INTERRUPTS();                           \
        for( ; ; )                                          \
        ;                                                   \
    }

#define configINCLUDE_APPLICATION_DEFINED_PRIVILEGED_FUNCTIONS  0
#define configTOTAL_MPU_REGIONS                                  8
#define configTEX_S_C_B_FLASH                                    0x07UL
#define configTEX_S_C_B_SRAM                                     0x07UL
#define configENFORCE_SYSTEM_CALLS_FROM_KERNEL_ONLY              1
#define configALLOW_UNPRIVILEGED_CRITICAL_SECTIONS               0
#define configUSE_MPU_WRAPPERS_V1                                0
#define configPROTECTED_KERNEL_OBJECT_POOL_SIZE                  10
#define configSYSTEM_CALL_STACK_SIZE                             128
#define configENABLE_ACCESS_CONTROL_LIST                         1

#define configUSE_TASK_NOTIFICATIONS                   1
#define configUSE_MUTEXES                              1
#define configUSE_RECURSIVE_MUTEXES                    1
#define configUSE_COUNTING_SEMAPHORES                  1
#define configUSE_QUEUE_SETS                           0
#define configUSE_APPLICATION_TASK_TAG                 1

#define INCLUDE_vTaskPrioritySet                       1
#define INCLUDE_uxTaskPriorityGet                      1
#define INCLUDE_vTaskDelete                            1
#define INCLUDE_vTaskSuspend                           1
#define INCLUDE_xResumeFromISR                         1
#define INCLUDE_vTaskDelayUntil                        1
#define INCLUDE_vTaskDelay                             1
#define INCLUDE_xTaskGetSchedulerState                 1
#define INCLUDE_xTaskGetCurrentTaskHandle              1
#define INCLUDE_uxTaskGetStackHighWaterMark            1
#define INCLUDE_xTaskGetIdleTaskHandle                 0
#define INCLUDE_eTaskGetState                          1
#define INCLUDE_xEventGroupSetBitFromISR               1
#define INCLUDE_xTimerPendFunctionCall                 0
#define INCLUDE_xTaskAbortDelay                        0
#define INCLUDE_xTaskGetHandle                         0
#define INCLUDE_xTaskResumeFromISR                     0
#define INCLUDE_xSemaphoreGetMutexHolder               0

#define configENABLE_ISR_STACK_INIT                    0

#ifndef __TI_COMPILER_VERSION__
#define xPortPendSVHandler                             PendSV_Handler
#define vPortSVCHandler                                SVC_Handler
#define xPortSysTickHandler                            SysTick_Handler
#endif

#endif /* FREERTOS_CONFIG_H */
