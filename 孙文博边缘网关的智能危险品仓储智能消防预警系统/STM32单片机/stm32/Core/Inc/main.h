/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32u5xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "tpm300a.h"  // TPM-300A 空气质量传感器驱�?
#include "oled.h"     // OLED显示屏驱�?
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/*=============================================================================
 * 烟雾�?测系�? - 全局变量和类型定�?
 *============================================================================*/

/**
 * @brief 烟雾�?测状态变�?
 * @note 这些变量用于烟雾�?测状态机，在RTOS任务中更�?
 */
extern uint8_t smoke_detected;          // 烟雾�?测状态：1=�?测到烟雾�?0=无烟�?
extern uint32_t pc4_blink_last_time;    // PC4上次状�?�切换时间（用于慢�?�闪烁）
extern uint8_t pc4_state;               // PC4当前状�?�：1=高电平，0=低电�?
extern uint32_t pa7_blink_last_time;    // PA7上次状�?�切换时间（用于快�?�闪烁）
extern uint8_t pa7_state;               // PA7当前状�?�：1=高电平，0=低电�?

extern uint8_t gas_alarm;               // 气体报警状�?�：1=气体泄漏，0=正常
extern uint32_t gas_alarm_blink_time;   // 气体报警闪烁时间
extern uint8_t gas_alarm_state;         // 气体报警闪烁状�?�：1=高，0=�??

/**
 * @brief 警报灯控制模式（PA7引脚�?
 * @details 
 *   - AUTO: 根据烟雾�?测自动控制（有烟雾时快�?�闪�?200ms�?
 *   - MANUAL_ON: 手动强制�?启（持续高电平）
 *   - MANUAL_OFF: 手动强制关闭（持续低电平�?
 */
typedef enum {
    ALARM_MODE_AUTO = 0,        // 自动模式：根据烟雾检测控�?
    ALARM_MODE_MANUAL_ON = 1,   // 手动打开：强制PA7高电�?
    ALARM_MODE_MANUAL_OFF = 2   // 手动关闭：强制PA7低电�?
} AlarmMode_t;

extern AlarmMode_t alarm_mode;  // 当前警报灯控制模�?

/**
 * @brief 蜂鸣器控制模式（PA15引脚�?
 * @details 
 *   - AUTO: 根据烟雾�?测自动控�?
 *   - MANUAL_ON: 手动强制�?启（"滴滴�?"效果�?
 *   - MANUAL_OFF: 手动强制关闭（静音）
 * @note 蜂鸣器采用双层控制：节奏控制�?150ms�?+100ms停）+ 音调控制�?1ms切换�?
 */
typedef enum {
    BUZZER_MODE_AUTO = 0,       // 自动模式：根据烟雾检测控�?
    BUZZER_MODE_MANUAL_ON = 1,  // 手动打开：强制蜂鸣器�?
    BUZZER_MODE_MANUAL_OFF = 2  // 手动关闭：强制蜂鸣器静音
} BuzzerMode_t;

extern BuzzerMode_t buzzer_mode;        // 当前蜂鸣器控制模�?

/**
 * @brief 蜂鸣器控制变量（PA15引脚�?
 */
extern uint32_t buzzer_beep_last_time;  // 上次切换"�?"节奏的时间（ms�?
extern uint32_t buzzer_tone_last_time;  // 上次切换音调的时间（ms�?
extern uint8_t buzzer_beep_state;       // 当前"�?"状�?�：1=响，0=静音
extern uint8_t buzzer_tone_state;       // 当前音调状�?�：1=高，0=�?

/**
 * @brief 震动马达控制模式（PC7引脚�?
 * @details 
 *   - AUTO: 根据烟雾�?测自动控制（有烟雾时震动�?
 *   - MANUAL_ON: 手动强制�?启（持续震动�?
 *   - MANUAL_OFF: 手动强制关闭（停止震动）
 */
typedef enum {
    VIBRATION_MODE_AUTO = 0,        // 自动模式：根据烟雾检测控�?
    VIBRATION_MODE_MANUAL_ON = 1,   // 手动打开：强制震�?
    VIBRATION_MODE_MANUAL_OFF = 2   // 手动关闭：强制停�?
} VibrationMode_t;

extern VibrationMode_t vibration_mode;  // 当前震动控制模式

/*=============================================================================
 * 传感器读取函�?
 *============================================================================*/

/**
 * @brief MQ2烟雾传感器读取和打印函数
 * @details 
 *   - 使用数字输出模式（DO引脚PB9�?
 *   - 当检测到烟雾时，自动更新smoke_detected标志
 *   - 通过WiFi发�?�烟雾状态（MQ2:SMOKE �? MQ2:CLEAN�?
 * @note �?要在RTOS任务中周期调用（建议1秒）
 */
void MQ2_ReadAndPrint(void);

/**
 * @brief TPM-300A空气质量传感器读取和打印函数
 * @details 
 *   - 读取TVOC、CO2、CH2O三种气体数据
 *   - 通过UART3接收传感器数�?
 *   - 通过WiFi发�?�数据到云端
 * @note �?要在RTOS任务中周期调用（建议1秒）
 */
void TPM300A_ReadAndPrint(void);

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define MQ2_D0_Pin GPIO_PIN_9
#define MQ2_D0_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/**
 * @brief 主要外设引脚分配说明
 * 
 * == 传感器接�? ==
 * - MQ2烟雾传感�?:  PB9 (数字输入DO)
 * - SHT20温湿�?:    I2C1 (PB6=SCL, PB7=SDA)
 * - TPM-300A空气质量: UART3 (PC11=RX)
 * - OLED显示�?:     软件I2C (PB13=SCL, PB14=SDA)
 * 
 * == 控制输出 ==
 * - PA7: 警报灯（可闪烁控制）
 * - PC4: 指示灯（慢�?�闪烁）
 * - PA15: 蜂鸣器（"滴滴�?"效果�?
 * - PC7: 震动马达
 * - PC6: 通风系统控制
 * 
 * == 通信接口 ==
 * - UART1: 调试串口 (PA9=TX, PA10=RX) - 115200bps
 * - UART5: WiFi模块 (PD2=TX, PC12=RX) - 115200bps
 */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
