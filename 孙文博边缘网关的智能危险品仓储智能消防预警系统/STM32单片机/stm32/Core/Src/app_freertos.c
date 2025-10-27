/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : app_freertos.c
  * Description        : Code for freertos applications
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

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os2.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "wifi.h"
#include "sht20.h"
#include "bsp_mq2.h"
#include "tpm300a.h"  // TPM-300A air quality sensor driver
#include "usart.h"
#include "oled.h"
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for defaultTask */
osThreadId_t defaultTaskHandle;
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .priority = (osPriority_t) osPriorityNormal,
  .stack_size = 512 * 4
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartDefaultTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */
  /* creation of defaultTask */
  defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}
/* USER CODE BEGIN Header_StartDefaultTask */
/**
* @brief Function implementing the defaultTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartDefaultTask */
void StartDefaultTask(void *argument)
{
  /* USER CODE BEGIN defaultTask */
  
  // Task local variables
  uint16_t temp, hum;
  static uint32_t last_sensor_read_time = 0;
  static uint32_t last_stack_check_time = 0;
  
  // 外部变量声明
  extern volatile int flag;
  extern uint8_t RecvBuf5[2048];
  extern uint8_t RecvBuf1[2048];
  extern MQ2_HandleTypeDef hmq2;
  
  // smoke_detected等变量已在main.h中声�?
  
  u1_printf("[RTOS] DefaultTask started!\r\n");
  
  // WiFi硬件诊断（在配置之前�?
  u1_printf("\r\n=== WiFi Hardware Diagnostics ===\r\n");
  WiFi_TestHardware();
  WiFi_SendTestAT();
  
  // WiFi配置（在RTOS任务中执行）
  u1_printf("\r\n=== WiFi Configuration START ===\r\n");
  
  // 设置不自动连�?
  u1_printf("[1/6] Configuring CWAUTOCONN=0...\r\n");
  if(wifi_config("AT+CWAUTOCONN=0", 100) == 0)
      u1_printf("[1/6] Stop auto successfully\n");
  else
      u1_printf("[1/6] Stop auto FAILED\n");
  
  // 设置站点模式
  u1_printf("[2/6] Configuring Station Mode...\r\n");
  if(wifi_config("AT+CWMODE=1", 100) == 0)
      u1_printf("[2/6] Station Mode successfully\n");
  else
      u1_printf("[2/6] Station Mode FAILED\n");

  // 连接热点
  u1_printf("[3/6] Connecting to AP (may take up to 30s)...\r\n");
  if(wifi_connect("008", "liuzhaoyang") == 0)
      u1_printf("[3/6] AP connect successfully\n");
  else
      u1_printf("[3/6] AP connect FAILED\n");
  
  u1_printf("[4/6] Connecting to TCP server (may take up to 7s)...\r\n");
  if(wifi_connecTCP("192.168.43.128", 8888) == 0)
      u1_printf("[4/6] TCP connect successfully\n");
  else
      u1_printf("[4/6] TCP connect FAILED\n");
  
  // 设置通�?�模�?
  u1_printf("[5/6] Configuring CIPMODE=1...\r\n");
  if(wifi_config("AT+CIPMODE=1", 100) == 0)
      u1_printf("[5/6] CIPMODE=1 successfully\n");
  else
      u1_printf("[5/6] CIPMODE=1 FAILED\n");
  
  // 启动数据发�??
  u1_printf("[6/6] Starting CIPSEND...\r\n");
  if(wifi_config("AT+CIPSEND", 100) == 0)
      u1_printf("[6/6] CIPSEND successfully\n");
  else
      u1_printf("[6/6] CIPSEND FAILED\n");
  /* Infinite loop */
  for(;;)
  {
    // ========== 气体报警优先级最高 ==========
    // 当检测到气体泄漏时，设备快速闪烁（比烟雾报警快一倍）
    if(gas_alarm == 1)
    {
        // PA7警报灯：超快闪烁 - 每100ms切换（烟雾是200ms）
        if(osKernelGetTickCount() - gas_alarm_blink_time >= 100)
        {
            gas_alarm_state = !gas_alarm_state;
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, gas_alarm_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
            gas_alarm_blink_time = osKernelGetTickCount();
        }
        
        // PC7震动马达：持续强烈震动（气体泄漏危险等级高）
        if(vibration_mode == VIBRATION_MODE_AUTO)
        {
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);
        }
        
        // PA15蜂鸣器：急促"哔哔"声 - 响50ms，停50ms（烟雾是150ms响+100ms停）
        uint32_t current_time = osKernelGetTickCount();
        uint32_t beep_elapsed = current_time - buzzer_beep_last_time;
        
        if(beep_elapsed >= 100)  // 100ms一个周期（50ms响+50ms停）
        {
            buzzer_beep_last_time = current_time;
            buzzer_beep_state = 1;
            beep_elapsed = 0;
        }
        else if(beep_elapsed >= 50)  // 响50ms后，进入静音50ms
        {
            buzzer_beep_state = 0;
        }
        else  // 前50ms，保持响
        {
            buzzer_beep_state = 1;
        }
        
        // 控制音调（只在响的期间切换）
        if(buzzer_beep_state == 1)
        {
            if(current_time - buzzer_tone_last_time >= 1)
            {
                buzzer_tone_state = !buzzer_tone_state;
                HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, buzzer_tone_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
                buzzer_tone_last_time = current_time;
            }
        }
        else
        {
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);
            buzzer_tone_state = 0;
        }
    }
    // ========== 烟雾报警（气体报警不活跃时才执行） ==========
    else if(smoke_detected == 1)
    {
        // 警报灯控制：手动模式优先
        if(alarm_mode == ALARM_MODE_MANUAL_ON)
        {
            // 手动模式：强制PA7高电�?
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
        }
        else if(alarm_mode == ALARM_MODE_AUTO)
        {
            // PA7快�?�闪烁：�?200ms切换�?�?
            if(osKernelGetTickCount() - pa7_blink_last_time >= 200)
            {
                pa7_state = !pa7_state;
                HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, pa7_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
                pa7_blink_last_time = osKernelGetTickCount();
            }
        }
        
        // 震动马达：持续震动
        if(vibration_mode == VIBRATION_MODE_AUTO)
        {
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);
        }
        
        // 蜂鸣器：普通"哔哔"声（150ms响+100ms停）
        if(buzzer_mode == BUZZER_MODE_AUTO)
        {
            uint32_t current_time = osKernelGetTickCount();
            uint32_t beep_elapsed = current_time - buzzer_beep_last_time;
            
            if(beep_elapsed >= 250)
            {
                buzzer_beep_last_time = current_time;
                buzzer_beep_state = 1;
                beep_elapsed = 0;
            }
            else if(beep_elapsed >= 150)
            {
                buzzer_beep_state = 0;
            }
            else
            {
                buzzer_beep_state = 1;
            }
            
            if(buzzer_beep_state == 1)
            {
                if(current_time - buzzer_tone_last_time >= 1)
                {
                    buzzer_tone_state = !buzzer_tone_state;
                    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, buzzer_tone_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
                    buzzer_tone_last_time = current_time;
                }
            }
            else
            {
                HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);
                buzzer_tone_state = 0;
            }
        }
    }
    // ========== 无报警时：恢复正常控制 ==========
    else
    {
        // 关闭所有气体报警相关的设备
        gas_alarm_state = 0;
        
        // 警报灯控制：手动模式优先
        if(alarm_mode == ALARM_MODE_MANUAL_ON)
        {
            // 手动模式：强制PA7高电�?
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
        }
        else if(alarm_mode == ALARM_MODE_MANUAL_OFF)
        {
            // 手动关闭：强制PA7低电�?
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
        }
        else if(alarm_mode == ALARM_MODE_AUTO)
        {
            // 自动模式：无烟雾时PA7保持低电平
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
            pa7_state = 0;
        }
        
        // 无报警时，震动马达自动模式下应该关闭
        if(vibration_mode == VIBRATION_MODE_AUTO)
        {
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);
        }
    }
    
    // PC4闪烁控制（有烟雾时）
    if(smoke_detected == 1)
    {
        // PC4慢�?�闪烁：�?1秒切换一�?
        if(osKernelGetTickCount() - pc4_blink_last_time >= 1000)
        {
            pc4_state = !pc4_state;
            pc4_blink_last_time = osKernelGetTickCount();
        }
    }
    
    // ========== 手动模式控制（优先级最高，可覆盖自动报警） ==========
    // 震动马达手动控制 - PC7
    if(vibration_mode == VIBRATION_MODE_MANUAL_ON)
    {
        // 手动打开模式：强制震�?
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);
    }
    else if(vibration_mode == VIBRATION_MODE_MANUAL_OFF)
    {
        // 手动关闭模式：强制停�?
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);
    }
    // 自动模式下，震动由气体报警和烟雾报警控制（已在上面实现）
    
    // 蜂鸣器手动控制 - PA15
    if(buzzer_mode == BUZZER_MODE_MANUAL_ON)
    {
        // 手动打开模式：强制蜂鸣器�?
        uint32_t current_time = osKernelGetTickCount();
        uint32_t beep_elapsed = current_time - buzzer_beep_last_time;
        
        if(beep_elapsed >= 250)  // �?个完�?"�?"周期结束
        {
            buzzer_beep_last_time = current_time;
            buzzer_beep_state = 1;
            beep_elapsed = 0;
        }
        else if(beep_elapsed >= 150)  // �?150ms后，进入静音100ms
        {
            buzzer_beep_state = 0;
        }
        else
        {
            buzzer_beep_state = 1;
        }
        
        if(buzzer_beep_state == 1)
        {
            if(current_time - buzzer_tone_last_time >= 1)
            {
                buzzer_tone_state = !buzzer_tone_state;
                HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, buzzer_tone_state ? GPIO_PIN_SET : GPIO_PIN_RESET);
                buzzer_tone_last_time = current_time;
            }
        }
        else
        {
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);
            buzzer_tone_state = 0;
        }
    }
    else if(buzzer_mode == BUZZER_MODE_MANUAL_OFF)
    {
        // 手动关闭模式：强制蜂鸣器静音
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);
        buzzer_beep_state = 0;
        buzzer_tone_state = 0;
    }
    // 自动模式下，蜂鸣器由气体报警和烟雾报警控制（已在上面实现）
    
    // WiFi命令处理（ESP8266 返回数据�?
    if(flag == 1)
    {
        u1_printf("[WiFi] 接收到云端命�?: %s\r\n", (char*)RecvBuf5);
        
        // ========== �?级响应：警报灯控�? ==========
        // 注意：命令匹配顺序很重要！长命令必须放在前面
        
        // 复杂命令格式 - 必须先检查长命令
        if(strstr((char*)RecvBuf5, "ALARM_LIGHT:ON") != NULL)
        {
            // 切换到手动打�?模式
            alarm_mode = ALARM_MODE_MANUAL_ON;
            u5_printf("[一级响应] 打开警报灯\r\n");
        }
        else if(strstr((char*)RecvBuf5, "ALARM_LIGHT:OFF") != NULL)
        {
            // 切换到自动模式（关闭指令=恢复自动控制�?
            alarm_mode = ALARM_MODE_AUTO;
            u5_printf("[一级响应] 关闭警报灯（恢复自动模式）\r\n");
        }
        // �?单命令格�? - 只匹配单独的"a"（不包含在其他命令中�?
        else if(strcmp((char*)RecvBuf5, "a") == 0 || strcmp((char*)RecvBuf5, "a\r\n") == 0 || strcmp((char*)RecvBuf5, "a\n") == 0)
        {
            // 切换到手动打�?模式
            alarm_mode = ALARM_MODE_MANUAL_ON;
            u5_printf("[一级响应] 打开警报灯\r\n");
        }
        else if(strstr((char*)RecvBuf5, "UPLOAD_ALARM:START") != NULL)
        {
            // TODO: 你在这里写开始上传警报信息的代码
            u5_printf("[一级响应] �?始上传警报信息\r\n");
        }
        else if(strstr((char*)RecvBuf5, "UPLOAD_ALARM:STOP") != NULL)
        {
            // TODO: 你在这里写停止上传警报信息的代码
            u5_printf("[一级响应] 停止上传警报信息\r\n");
        }
        
        // ========== 二级响应 ==========
        else if(strstr((char*)RecvBuf5, "VENTILATION:CLOSE") != NULL)
        {
            // TODO: 你在这里写关闭�?�风系统的代�?
            HAL_GPIO_WritePin(GPIOC,GPIO_PIN_6,GPIO_PIN_RESET);

            u5_printf("[二级响应] 关闭通风系统\r\n");
        }
        else if(strstr((char*)RecvBuf5, "VENTILATION:OPEN") != NULL)
        {
            // TODO: 你在这里写打�?通风系统的代�?
            HAL_GPIO_WritePin(GPIOC,GPIO_PIN_6,GPIO_PIN_SET);
            u5_printf("[二级响应] 打开通风系统\r\n");
        }
        else if(strstr((char*)RecvBuf5, "PIPELINE:CLOSE") != NULL)
        {
            // TODO: 你在这里写关闭输送管道的代码
            u5_printf("[二级响应] 关闭输�?�管道\r\n");
        }
        else if(strstr((char*)RecvBuf5, "PIPELINE:OPEN") != NULL)
        {
            // TODO: 你在这里写打�?输�?�管道的代码
            u5_printf("[二级响应] 打开输�?�管道\r\n");
        }
        else if(strstr((char*)RecvBuf5, "SECONDARY_ALARM:ON") != NULL)
        {
            // TODO: 你在这里写开启二级警报的代码
					HAL_GPIO_WritePin(GPIOA,GPIO_PIN_15,1);
            u5_printf("[二级响应] �?启二级警报\r\n");
        }
        else if(strstr((char*)RecvBuf5, "SECONDARY_ALARM:OFF") != NULL)
        {
            // TODO: 你在这里写关闭二级警报的代码
					HAL_GPIO_WritePin(GPIOA,GPIO_PIN_15,0);
            u5_printf("[二级响应] 关闭二级警报\r\n");
        }
        else if(strstr((char*)RecvBuf5, "FIRE_EXTINGUISHER:START") != NULL)
        {
            // TODO: 你在这里写启动灭火器的代�?
            u5_printf("[二级响应] 启动灭火器\r\n");
        }
        else if(strstr((char*)RecvBuf5, "FIRE_EXTINGUISHER:STOP") != NULL)
        {
            // TODO: 你在这里写停止灭火器的代�?
            u5_printf("[二级响应] 停止灭火器\r\n");
        }
        
        // ========== 三级响应 ==========
        else if(strstr((char*)RecvBuf5, "TERTIARY_ALARM:ON") != NULL)
        {
            // 切换到手动打�?模式 - 强制蜂鸣器响
            buzzer_mode = BUZZER_MODE_MANUAL_ON;
            buzzer_beep_last_time = osKernelGetTickCount();  // 初始化时�?
            buzzer_beep_state = 1;  // 从响的状态开�?
            u5_printf("[三级响应] 打开三级警报器\r\n");
        }
        else if(strstr((char*)RecvBuf5, "TERTIARY_ALARM:OFF") != NULL)
        {
            // 切换到自动模�? - 恢复自动控制
            buzzer_mode = BUZZER_MODE_AUTO;
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);  // 确保关闭
            u5_printf("[三级响应] 关闭三级警报器（恢复自动模式）\r\n");
        }
        else if(strstr((char*)RecvBuf5, "TERTIARY_LIGHT:ON") != NULL)
        {
            // TODO: 你在这里写打�?三级警报灯的代码
            alarm_mode = ALARM_MODE_MANUAL_ON;
            u5_printf("[三级响应] 打开三级警报灯\r\n");
        }
        else if(strstr((char*)RecvBuf5, "TERTIARY_LIGHT:OFF") != NULL)
        {
            // TODO: 你在这里写关闭三级警报灯的代�?
            alarm_mode = ALARM_MODE_AUTO;
            u5_printf("[三级响应] 关闭三级警报灯\r\n");
        }
        else if(strstr((char*)RecvBuf5, "ALARM_VIBRATION:ON") != NULL)
        {
            // 切换到手动打�?模式 - 强制震动
            vibration_mode = VIBRATION_MODE_MANUAL_ON;
            u5_printf("[三级响应] 打开警报振动\r\n");
        }
        else if(strstr((char*)RecvBuf5, "ALARM_VIBRATION:OFF") != NULL)
        {
            // 切换到自动模�? - 恢复自动控制
            vibration_mode = VIBRATION_MODE_AUTO;
            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);  // 确保停止
            u5_printf("[三级响应] 关闭警报振动（恢复自动模式）\r\n");
        }
        else if(strstr((char*)RecvBuf5, "FIRE_EXTINGUISHER:INCREASE") != NULL)
        {
            // TODO: 你在这里写加大灭火器功率的代�?
            u5_printf("[三级响应] 加大灭火器功率\r\n");
        }
        else if(strstr((char*)RecvBuf5, "FIRE_EXTINGUISHER:NORMAL") != NULL)
        {
            // TODO: 你在这里写灭火器恢复正常功率的代�?
            u5_printf("[三级响应] 灭火器恢复正常功率\r\n");
        }
        
        // ========== 恢复自动模式命令 ==========
        else if(strstr((char*)RecvBuf5, "AUTO_MODE") != NULL)
        {
            // 切换回自动模式（警报�?+蜂鸣�?+震动�?
            alarm_mode = ALARM_MODE_AUTO;
            buzzer_mode = BUZZER_MODE_AUTO;
            vibration_mode = VIBRATION_MODE_AUTO;
            u5_printf("[系统] 恢复自动烟雾�?测模式\r\n");
        }
        
        // ========== 未知命令 ==========
        else
        {
            u5_printf("[警告] 未知的云端命�?: %s\r\n", (char*)RecvBuf5);
        }
        
        // 清空接收缓冲�?
        memset(RecvBuf5, 0, sizeof(RecvBuf5));
        flag = 0;
    }
    
    else if(flag == 2)
    {
        u5_printf("%s\r\n", (char*)RecvBuf1);
        memset(RecvBuf1, 0, sizeof(RecvBuf1));
        flag = 0;
    }
    else
    {
        // �?1秒读取一次传感器
        if(osKernelGetTickCount() - last_sensor_read_time > 1000)
        {
            // 读取温湿度传感器
            temp = SHT20_Get_Data(TEMP_CMD);
            hum = SHT20_Get_Data(HUM_CMD);
            SHT20_Digital_to_Analog(temp, hum);
            
            
            // MQ-2 烟雾传感器读�?
            MQ2_ReadAndPrint();
            
            // TPM-300A 空气质量传感器读�?
            TPM300A_ReadAndPrint();
            
            // Update OLED display with sensor data
            float temp_c = temp * 175.72 / 65536 - 46.85;
            float hum_pct = hum * 125.0 / 65536 - 6.0;
            float tvoc_val = TPM300A_GetTVOC();
            float ch2o_val = TPM300A_GetCH2O();
            uint16_t co2_val = TPM300A_GetCO2();
            
            // 检测气体泄漏（TVOC > 1.4 mg/m³ 或 CH2O > 0.4 mg/m³ 或 CO2 > 1000 ppm）
            if(tvoc_val > 1.4 || ch2o_val > 0.4 || co2_val > 1000)
            {
                // 持续发送气体泄漏警报信息
                u5_printf("Alarm Alarm Get leak\n");
                // 设置气体报警状态
                gas_alarm = 1;
                HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);  
            }
            else
            {
                // 气体浓度正常
                gas_alarm = 0;
                HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
            }
            // Display format with units (8 lines, 128 pixels wide)
            char buffer[20];
            
            // Line 0-1: Temperature and Humidity with units
            sprintf(buffer, "T:%.1fC H:%.0f%%", temp_c, hum_pct);
            OledShowString(0, 0, (uint8_t*)buffer, OLED_FONT_8X16);
            
            // Line 2-3: TVOC with unit (mg/m3)
            OledShowString(0, 2, (uint8_t*)"TVOC:", OLED_FONT_8X16);
            sprintf(buffer, "%.2fmg/m3", tvoc_val);
            OledShowString(40, 2, (uint8_t*)buffer, OLED_FONT_8X16);
            
            // Line 4-5: CO2 with unit (ppm)
            OledShowString(0, 4, (uint8_t*)"CO2:", OLED_FONT_8X16);
            sprintf(buffer, "%dppm  ", co2_val);
            OledShowString(32, 4, (uint8_t*)buffer, OLED_FONT_8X16);
            
            // Line 6-7: CH2O with unit and Smoke status
            OledShowString(0, 6, (uint8_t*)"CH2O:", OLED_FONT_8X16);
            sprintf(buffer, "%.2f", ch2o_val);
            OledShowString(40, 6, (uint8_t*)buffer, OLED_FONT_8X16);
            if(smoke_detected)
                OledShowString(88, 6, (uint8_t*)"SMK!", OLED_FONT_8X16);
            else
                OledShowString(88, 6, (uint8_t*)"    ", OLED_FONT_8X16);
            
            last_sensor_read_time = osKernelGetTickCount();
        }
        
        // �?10秒检查一次栈使用情况和堆内存
        if(osKernelGetTickCount() - last_stack_check_time > 10000)
        {
            // 栈使用情�?
            UBaseType_t stack_high_water = uxTaskGetStackHighWaterMark(NULL);
            u1_printf("\r\n=== RTOS Health Check ===\r\n");
            u1_printf("[Stack] Remaining: %u bytes (栈剩�?: %u字节)\r\n", 
                     stack_high_water * 4, stack_high_water * 4);
            
            // 堆内存使用情�?
            size_t free_heap = xPortGetFreeHeapSize();
            size_t min_free_heap = xPortGetMinimumEverFreeHeapSize();
            u1_printf("[Heap] Free: %u bytes, Min Ever Free: %u bytes\r\n", 
                     free_heap, min_free_heap);
            
            // 警告�?�?
            if(stack_high_water * 4 < 512)
            {
                u1_printf("[WARNING] Stack running low! 栈空间不足！\r\n");
            }
            if(free_heap < 1024)
            {
                u1_printf("[WARNING] Heap running low! 堆内存不足！\r\n");
            }
            u1_printf("==========================\r\n\r\n");
            
            last_stack_check_time = osKernelGetTickCount();
        }
    }
    
    osDelay(50);  // 增加延时�?50ms，降低CPU占用（原�?10ms太频繁）
  }
  /* USER CODE END defaultTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/**
  * @brief  Stack overflow hook (called by FreeRTOS when stack overflow detected)
  * @param  xTask: Task handle
  * @param  pcTaskName: Task name
  * @retval None
  */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    /* Disable interrupts to prevent further corruption */
    taskDISABLE_INTERRUPTS();
    
    /* Hang here */
    for(;;)
    {
        /* Blink LED to indicate error (if possible) */
        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_7);
        for(volatile int i = 0; i < 1000000; i++);
    }
}

/* USER CODE END Application */

