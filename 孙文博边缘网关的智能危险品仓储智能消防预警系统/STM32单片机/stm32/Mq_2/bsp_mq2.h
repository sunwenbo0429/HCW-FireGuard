/**
  ******************************************************************************
  * @file    bsp_mq2.h
  * @author  Optimized Driver
  * @version V2.1 (DO Mode)
  * @date    2025-10-19
  * @brief   MQ-2 Gas Sensor Driver Header File (Digital Output Mode)
  *          
  * Features:
  *   - Digital output (DO) mode - simple HIGH/LOW detection
  *   - 30-second preheat mechanism
  *   - Debouncing for stable detection
  *   - Statistics tracking
  *   - Non-blocking operation
  * 
  * Hardware Requirements:
  *   - MQ-2 sensor DO pin connected to PA0 (GPIO input with pull-up)
  *   - Recommended: 5V power supply for heater
  *   - DO output: LOW when smoke detected, HIGH when clean air
  * 
  * Usage Example:
  *   MQ2_HandleTypeDef hmq2;
  *   MQ2_Init(&hmq2);
  *   
  *   while(!MQ2_IsPreheatComplete(&hmq2)) {
  *       HAL_Delay(1000);
  *   }
  *   
  *   while(1) {
  *       MQ2_StatusTypeDef status = MQ2_CheckSmoke(&hmq2);
  *       if(status == MQ2_STATUS_OK) {
  *           if(MQ2_IsSmokeDetected(&hmq2)) {
  *               // Smoke detected!
  *           }
  *       }
  *       HAL_Delay(100);
  *   }
  * 
  ******************************************************************************
  */

#ifndef __BSP_MQ2_H
#define __BSP_MQ2_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdint.h>
#include <stdbool.h>

/* Exported constants --------------------------------------------------------*/

/** @defgroup MQ2_Hardware_Configuration Hardware Configuration
  * @brief GPIO configuration parameters
  * @{
  */
#define MQ2_DO_PIN              GPIO_PIN_9         /**< GPIO pin for MQ-2 DO (PB13) */
#define MQ2_DO_GPIO_PORT        GPIOB               /**< GPIO port for MQ-2 DO */
/**
  * @}
  */

/** @defgroup MQ2_Timing_Parameters Timing Parameters
  * @brief Timing related constants
  * @{
  */
#define MQ2_PREHEAT_TIME        0       /**< Preheat time in ms (0 = disabled for testing) */
#define MQ2_DEBOUNCE_TIME       100     /**< Debounce time in ms to avoid false triggers */
/**
  * @}
  */

/* Exported types ------------------------------------------------------------*/

/** 
  * @brief MQ-2 Sensor Status Enumeration
  */
typedef enum {
    MQ2_STATUS_OK = 0,          /**< Sensor ready and operating normally */
    MQ2_STATUS_ERROR,           /**< Sensor error or malfunction */
    MQ2_STATUS_PREHEATING       /**< Sensor is preheating (not ready) */
} MQ2_StatusTypeDef;

/** 
  * @brief MQ-2 Sensor Handle Structure (DO Mode)
  */
typedef struct {
    /* Status and State */
    MQ2_StatusTypeDef status;           /**< Current sensor status */
    uint8_t is_smoke_detected;          /**< Smoke detection flag (1=detected, 0=not detected) */
    
    /* Timing */
    uint32_t preheat_start_time;        /**< Preheat start timestamp (ms) */
    uint32_t last_state_change_time;    /**< Last state change time for debouncing */
    
    /* Debouncing */
    uint8_t last_raw_state;             /**< Last raw GPIO state (for debouncing) */
    uint8_t stable_state;               /**< Debounced stable state */
    
    /* Statistics */
    uint32_t total_reads;               /**< Total number of reads */
    uint32_t smoke_detect_count;        /**< Number of times smoke was detected */
} MQ2_HandleTypeDef;

/* Exported functions --------------------------------------------------------*/

/** @defgroup MQ2_Initialization_Functions Initialization Functions
  * @{
  */

/**
  * @brief  Initialize MQ-2 sensor (DO mode)
  * @param  hmq2: Pointer to MQ2 handle structure
  * @retval None
  */
void MQ2_Init(MQ2_HandleTypeDef *hmq2);

/**
  * @brief  Reset MQ-2 sensor to initial state
  * @param  hmq2: Pointer to MQ2 handle structure
  * @retval None
  */
void MQ2_Reset(MQ2_HandleTypeDef *hmq2);

/**
  * @}
  */

/** @defgroup MQ2_Detection_Functions Detection Functions
  * @{
  */

/**
  * @brief  Check for smoke detection (main detection function)
  * @param  hmq2: Pointer to MQ2 handle structure
  * @retval Sensor status (MQ2_STATUS_OK, MQ2_STATUS_PREHEATING, etc.)
  * @note   Call this function periodically (e.g., every 100ms)
  */
MQ2_StatusTypeDef MQ2_CheckSmoke(MQ2_HandleTypeDef *hmq2);

/**
  * @brief  Check if smoke is currently detected
  * @param  hmq2: Pointer to MQ2 handle structure
  * @retval true if smoke detected, false otherwise
  */
bool MQ2_IsSmokeDetected(MQ2_HandleTypeDef *hmq2);

/**
  * @brief  Read raw GPIO state (for debugging)
  * @param  hmq2: Pointer to MQ2 handle structure
  * @retval GPIO state: 0 = smoke detected (LOW), 1 = clean air (HIGH)
  */
uint8_t MQ2_ReadRawState(MQ2_HandleTypeDef *hmq2);

/**
  * @}
  */

/** @defgroup MQ2_Status_Functions Status Functions
  * @{
  */

/**
  * @brief  Check if preheat is complete
  * @param  hmq2: Pointer to MQ2 handle structure
  * @retval true if preheat complete, false otherwise
  */
bool MQ2_IsPreheatComplete(MQ2_HandleTypeDef *hmq2);

/**
  * @brief  Get remaining preheat time in seconds
  * @param  hmq2: Pointer to MQ2 handle structure
  * @retval Remaining preheat time in seconds (0 if complete)
  */
uint32_t MQ2_GetRemainingPreheatTime(MQ2_HandleTypeDef *hmq2);

/**
  * @brief  Get current sensor status
  * @param  hmq2: Pointer to MQ2 handle structure
  * @retval Current status
  */
MQ2_StatusTypeDef MQ2_GetStatus(MQ2_HandleTypeDef *hmq2);

/**
  * @brief  Get sensor statistics
  * @param  hmq2: Pointer to MQ2 handle structure
  * @param  total_reads: Pointer to store total reads (can be NULL)
  * @param  smoke_count: Pointer to store smoke detection count (can be NULL)
  * @retval None
  */
void MQ2_GetStatistics(MQ2_HandleTypeDef *hmq2, 
                       uint32_t *total_reads, 
                       uint32_t *smoke_count);

/**
  * @}
  */

#ifdef __cplusplus
}
#endif

#endif /* __BSP_MQ2_H */
