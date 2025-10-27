/**
  ******************************************************************************
  * @file    bsp_mq2.c
  * @author  Optimized Driver
  * @version V2.1 (DO Mode)
  * @date    2025-10-19
  * @brief   MQ-2 Gas Sensor Driver Implementation (Digital Output Mode)
  ******************************************************************************
  */

#include "bsp_mq2.h"

/**
  * @brief  Initialize MQ-2 sensor (DO mode)
  */
void MQ2_Init(MQ2_HandleTypeDef *hmq2)
{
    if (hmq2 == NULL) return;
    
    /* Initialize all fields to zero/default */
    hmq2->status = MQ2_STATUS_PREHEATING;
    hmq2->is_smoke_detected = 0;
    hmq2->preheat_start_time = HAL_GetTick();
    hmq2->last_state_change_time = 0;
    hmq2->last_raw_state = 1;  // Assume clean air initially (HIGH)
    hmq2->stable_state = 1;
    hmq2->total_reads = 0;
    hmq2->smoke_detect_count = 0;
}

/**
  * @brief  Reset MQ-2 sensor to initial state
  */
void MQ2_Reset(MQ2_HandleTypeDef *hmq2)
{
    if (hmq2 == NULL) return;
    
    hmq2->status = MQ2_STATUS_PREHEATING;
    hmq2->is_smoke_detected = 0;
    hmq2->preheat_start_time = HAL_GetTick();
    hmq2->last_state_change_time = 0;
    hmq2->last_raw_state = 1;
    hmq2->stable_state = 1;
    hmq2->total_reads = 0;
    hmq2->smoke_detect_count = 0;
}

/**
  * @brief  Check if preheat is complete
  */
bool MQ2_IsPreheatComplete(MQ2_HandleTypeDef *hmq2)
{
    if (hmq2 == NULL) return false;
    
    uint32_t elapsed = HAL_GetTick() - hmq2->preheat_start_time;
    return (elapsed >= MQ2_PREHEAT_TIME);
}

/**
  * @brief  Get remaining preheat time in seconds
  */
uint32_t MQ2_GetRemainingPreheatTime(MQ2_HandleTypeDef *hmq2)
{
    if (hmq2 == NULL) return 0;
    
    uint32_t elapsed = HAL_GetTick() - hmq2->preheat_start_time;
    if (elapsed >= MQ2_PREHEAT_TIME) return 0;
    
    return (MQ2_PREHEAT_TIME - elapsed + 999) / 1000;  // Convert to seconds
}

/**
  * @brief  Read raw GPIO state (for debugging)
  */
uint8_t MQ2_ReadRawState(MQ2_HandleTypeDef *hmq2)
{
    if (hmq2 == NULL) return 1;
    
    // Read GPIO pin state
    // MQ-2 DO: LOW (0) = smoke detected, HIGH (1) = clean air
    GPIO_PinState pin_state = HAL_GPIO_ReadPin(MQ2_DO_GPIO_PORT, MQ2_DO_PIN);
    
    return (uint8_t)pin_state;
}

/**
  * @brief  Check for smoke detection (main detection function)
  */
MQ2_StatusTypeDef MQ2_CheckSmoke(MQ2_HandleTypeDef *hmq2)
{
    if (hmq2 == NULL) return MQ2_STATUS_ERROR;
    
    /* Check preheat status */
    if (!MQ2_IsPreheatComplete(hmq2))
    {
        hmq2->status = MQ2_STATUS_PREHEATING;
        return MQ2_STATUS_PREHEATING;
    }
    
    /* Read current GPIO state */
    uint8_t current_state = MQ2_ReadRawState(hmq2);
    hmq2->total_reads++;
    
    /* Debouncing logic */
    if (current_state != hmq2->last_raw_state)
    {
        /* State changed, record the time */
        hmq2->last_state_change_time = HAL_GetTick();
        hmq2->last_raw_state = current_state;
    }
    else
    {
        /* State is stable, check if debounce time has passed */
        uint32_t time_since_change = HAL_GetTick() - hmq2->last_state_change_time;
        
        if (time_since_change >= MQ2_DEBOUNCE_TIME)
        {
            /* State has been stable for debounce time, update stable state */
            if (hmq2->stable_state != current_state)
            {
                hmq2->stable_state = current_state;
                
                /* Update smoke detection flag */
                // DO pin: LOW (0) = smoke detected, HIGH (1) = clean air (correct logic)
                if (current_state == 0)
                {
                    hmq2->is_smoke_detected = 1;
                    hmq2->smoke_detect_count++;
                }
                else
                {
                    hmq2->is_smoke_detected = 0;
                }
            }
        }
    }
    
    hmq2->status = MQ2_STATUS_OK;
    return MQ2_STATUS_OK;
}

/**
  * @brief  Check if smoke is currently detected
  */
bool MQ2_IsSmokeDetected(MQ2_HandleTypeDef *hmq2)
{
    if (hmq2 == NULL) return false;
    return (hmq2->is_smoke_detected != 0);
}

/**
  * @brief  Get current sensor status
  */
MQ2_StatusTypeDef MQ2_GetStatus(MQ2_HandleTypeDef *hmq2)
{
    if (hmq2 == NULL) return MQ2_STATUS_ERROR;
    return hmq2->status;
}

/**
  * @brief  Get sensor statistics
  */
void MQ2_GetStatistics(MQ2_HandleTypeDef *hmq2, 
                       uint32_t *total_reads, 
                       uint32_t *smoke_count)
{
    if (hmq2 == NULL) return;
    
    if (total_reads != NULL)
    {
        *total_reads = hmq2->total_reads;
    }
    
    if (smoke_count != NULL)
    {
        *smoke_count = hmq2->smoke_detect_count;
    }
}
