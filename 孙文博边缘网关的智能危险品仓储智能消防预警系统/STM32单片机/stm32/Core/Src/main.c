/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "cmsis_os2.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "wifi.h"
#include "sht20.h"
#include "bsp_mq2.h"
#include "tpm300a.h"  // TPM-300A air quality sensor driver
#include "oled.h"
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

/* USER CODE BEGIN PV */
uint8_t RecvBuf1[2048];
uint8_t RecvBuf5[2048];
extern volatile uint32_t UART5_RecvCount;
extern volatile uint32_t USART1_RecvCount;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void SystemPower_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */


/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

volatile int flag=0;

MQ2_HandleTypeDef hmq2;

/* 烟雾�??测状态机变量 (全局变量，供RTOS任务使用) */
uint8_t smoke_detected = 0;          // 当前烟雾�??测状态：1=有烟雾，0=无烟�??
uint32_t pc4_blink_last_time = 0;    // PC4上次切换时间
uint8_t pc4_state = 0;               // PC4当前状�?�：1=高，0=�??
uint32_t pa7_blink_last_time = 0;    // PA7上次切换时间
uint8_t pa7_state = 0;               // PA7当前状�?�：1=高，0=�??

/* 气体报警状态机变量 (全局变量，供RTOS任务使用) */
uint8_t gas_alarm = 0;               // 当前气体报警状�?�：1=气体泄漏，0=正常
uint32_t gas_alarm_blink_time = 0;   // 气体报警闪烁时间
uint8_t gas_alarm_state = 0;         // 气体报警闪烁状�?�：1=高，0=�??

/* 警报灯控制模�?? (默认为自动模�??) */
AlarmMode_t alarm_mode = ALARM_MODE_AUTO;

/* 警报�??(蜂鸣�??)控制模式 (默认为自动模�??) */
BuzzerMode_t buzzer_mode = BUZZER_MODE_AUTO;

/* 警报�??(蜂鸣�??)控制变量 - PA15 */
uint32_t buzzer_beep_last_time = 0;  // 上次切换"�??"节奏的时�??
uint32_t buzzer_tone_last_time = 0;  // 上次切换音调的时�??
uint8_t buzzer_beep_state = 0;       // 当前"�??"状�?�：1=响，0=静音
uint8_t buzzer_tone_state = 0;       // 当前音调状�?�：1=高，0=�??

/* 震动马达控制模式 (默认为自动模�??) - PC7 */
VibrationMode_t vibration_mode = VIBRATION_MODE_AUTO;

/*=============================================================================
 * TPM-300A传感器数据读取函�?
 *============================================================================*/
static uint8_t tpm300a_initialized = 0;     // 初始化标志：用于首次发�?�数�?
static uint32_t tpm300a_print_counter = 0;  // 打印计数器：�?5次读取打印一次详细信�?

/**
 * @brief TPM-300A空气质量传感器数据读取和处理函数
 * @details 
 *   功能�?
 *   1. 读取TVOC、CO2、CH2O三种气体浓度
 *   2. �?5秒（5次调用）通过串口1打印详细状�?�和数据
 *   3. 当数据变化超过阈值时，�?�过WiFi发�?�到云端
 *   4. �?测数据全零异常情况并输出警告
 * 
 *   数据变化阈�?�：
 *   - TVOC: > 0.001 mg/m³
 *   - CH2O: > 0.001 mg/m³
 *   - CO2:  > 10 PPM
 * 
 *   WiFi发�?�格式：TVOC:xx.xx,CO2:xxx,CH2O:xx.xx
 * 
 * @note 
 *   - 应在RTOS任务中每1秒调用一�?
 *   - 使用静�?�变量保存上次数据，避免重复发�??
 *   - 首次调用会立即发送数据（不管数�?�）
 * 
 * @warning 
 *   - 如果UART3未正确初始化，数据会�?直为0
 *   - �?查硬件连接：PC11必须连接到TPM-300A的TX
 */
void TPM300A_ReadAndPrint(void)
{
    float tvoc, ch2o;
    uint16_t co2;
    static float last_tvoc = -1.0f;      // 上次TVOC值（-1表示未初始化�?
    static float last_ch2o = -1.0f;      // 上次CH2O�?
    static uint16_t last_co2 = 0;        // 上次CO2�?
    
    // 获取当前传感器数�?
    tvoc = TPM300A_GetTVOC();
    ch2o = TPM300A_GetCH2O();
    co2 = TPM300A_GetCO2();
    
    // �?5秒�?�过调试串口打印详细状�?�信�?
    tpm300a_print_counter++;
    if(tpm300a_print_counter >= 5)
    {
        tpm300a_print_counter = 0;
        
        // �?查UART3硬件状�?�（用于诊断通信问题�?
        extern UART_HandleTypeDef huart3;
        u1_printf("\r\n=== TPM-300A Status ===\r\n");
        u1_printf("UART3 State: %d (1=READY)\r\n", huart3.gState);
        u1_printf("UART3 RxState: %d (1=READY)\r\n", huart3.RxState);
        
        // 打印传感器数�?
        u1_printf("\r\n=== TPM-300A Sensor Data ===\r\n");
        u1_printf("TVOC: %.3f mg/m3\r\n", tvoc);
        u1_printf("CH2O: %.3f mg/m3 (Formaldehyde)\r\n", ch2o);
        u1_printf("CO2:  %u ppm\r\n", co2);
        
        // 数据全零异常�?�?
        if(tvoc == 0.0f && ch2o == 0.0f && co2 == 0)
        {
            u1_printf("\r\n*** WARNING: All data is ZERO! ***\r\n");
            u1_printf("Possible reasons:\r\n");
            u1_printf("1. TPM-300A TX not connected to PC11\r\n");
            u1_printf("2. Sensor not sending data\r\n");
            u1_printf("3. Check wiring and power\r\n");
        }
        u1_printf("============================\r\n");
    }
    
    // 数据变化�?测：当数据变化超过阈值时，�?�过WiFi发�?�到云端
    // 变化阈�?�：TVOC和CH2O > 0.001, CO2 > 10
    if(!tpm300a_initialized ||  // 首次调用
       (tvoc != last_tvoc && (tvoc - last_tvoc > 0.001f || last_tvoc - tvoc > 0.001f)) ||
       (ch2o != last_ch2o && (ch2o - last_ch2o > 0.001f || last_ch2o - ch2o > 0.001f)) ||
       (co2 != last_co2 && (co2 > last_co2 + 10 || last_co2 > co2 + 10)))
    {
        // 调试输出：显示数据变�?
        u1_printf("[TPM-300A] Data changed: TVOC=%.2f, CH2O=%.2f, CO2=%u\r\n", 
                 tvoc, ch2o, co2);
        
        // 通过WiFi发�?�到云端（简洁键值对格式�?
        u5_printf("TVOC:%.2f,CO2:%d,CH2O:%.2f\n", tvoc, co2, ch2o);
        osDelay(100);  // 等待ESP8266处理（�?�传模式�?要一定时间）
        
        // 更新上次数�??
        last_tvoc = tvoc;
        last_ch2o = ch2o;
        last_co2 = co2;
        tpm300a_initialized = 1;
    }
}

/*=============================================================================
 * MQ2烟雾传感器数据读取函�?
 *============================================================================*/
static uint8_t mq2_last_smoke_state = 0xFF;  // 上次烟雾状�?�（0xFF=未初始化�?
static uint8_t mq2_initialized = 0;          // 初始化标志：用于首次发�?�状�?

/**
 * @brief MQ2烟雾传感器数据读取和处理函数（数字输出模式）
 * @details 
 *   功能�?
 *   1. �?查传感器预热状�?�（如未完成则直接返回）
 *   2. 读取PB9引脚电平判断烟雾状�??
 *   3. 当状态变化时，更新全�?变量smoke_detected
 *   4. 控制警报系统（PA7警报灯�?�PC4指示灯�?�PC7震动、PA15蜂鸣器）
 *   5. 通过WiFi发�?�烟雾状态（MQ2:SMOKE �? MQ2:CLEAN�?
 * 
 *   �?测�?�辑�?
 *   - PB9 = 低电�? -> �?测到烟雾
 *   - PB9 = 高电�? -> 空气清洁
 * 
 *   报警动作（检测到烟雾时）�?
 *   - smoke_detected = 1
 *   - PA7: 快�?�闪烁（200ms周期�?
 *   - PC4: 慢�?�闪烁（1秒周期）
 *   - PC7: 震动马达�?�?
 *   - PA15: 蜂鸣器响�?
 * 
 * @note 
 *   - 应在RTOS任务中每1秒调用一�?
 *   - 只有状�?�改变时才发送WiFi数据，避免重复发�?
 *   - 使用去抖动机制，避免误触�?
 * 
 * @warning 
 *   - 预热未完成时不会进行�?�?
 *   - 预热时间可在bsp_mq2.h中配置（MQ2_PREHEAT_TIME�?
 */
void MQ2_ReadAndPrint(void)
{
  // 预热�?查：如果传感器未完成预热，直接返�?
  if(!MQ2_IsPreheatComplete(&hmq2))
  {
    return;  // 预热中，暂不�?�?
  }

  // 读取烟雾�?测状态（数字输出模式�?
  MQ2_StatusTypeDef status = MQ2_CheckSmoke(&hmq2);
  
  if(status == MQ2_STATUS_OK)  // 传感器工作正�?
  {
    bool smoke = MQ2_IsSmokeDetected(&hmq2);  // 获取当前烟雾�?测结�?
    uint8_t current_smoke_state = smoke ? 1 : 0;
    
    // 状�?�变化检测：只有在状态改变或首次调用时才处理
    if(current_smoke_state != mq2_last_smoke_state || !mq2_initialized)
    {
      
      // 根据�?测结果执行相应动�?
      if(smoke)  // ========== �?测到烟雾 ==========
      {
        // 通过WiFi发�?�烟雾警�?
        u5_printf("MQ2:SMOKE\n");
        osDelay(100);  // 等待ESP8266处理数据
				
				// 更新全局烟雾�?测状态标�?
				smoke_detected = 1;
				
				// 启动报警输出设备
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_SET);   // PC7: 震动马达�?�?
				HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET);  // PA15: 蜂鸣器开�?
				
				// PC4指示灯：设为高电平并�?始慢速闪烁（在RTOS主循环中处理�?1秒周期）
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_SET);
				pc4_state = 1;
				pc4_blink_last_time = osKernelGetTickCount();
				
				// PA7警报灯：设为高电平并�?始快速闪烁（在RTOS主循环中处理�?200ms周期�?
				HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);
				pa7_state = 1;
				pa7_blink_last_time = osKernelGetTickCount();
      }
      else  // ========== 空气清洁（无烟雾�? ==========
      {
        // 通过WiFi发�?�清洁状�?
        u5_printf("MQ2:CLEAN\n");
        osDelay(100);  // 等待ESP8266处理数据
				
				// 更新全局烟雾�?测状态标�?
				smoke_detected = 0;
				
				// PC4指示灯：恢复高电平（停止闪烁�?
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_SET);
				pc4_state = 1;
				
				// PA7警报灯：恢复低电平（停止闪烁，灯灭）
				HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);
				pa7_state = 0;
				
				// 关闭其他报警输出设备
				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_7, GPIO_PIN_RESET);   // PC7: 震动马达关闭
				HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);  // PA15: 蜂鸣器关�?
				HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_2);                // TIM3_CH2: PWM停止
      }
      
      // 更新上次状�??
      mq2_last_smoke_state = current_smoke_state;
      mq2_initialized = 1;  // 标记为已初始�?
    }
  }
  else if(status == MQ2_STATUS_PREHEATING)
  {
    // 传感器预热中，暂不处�?
  }
  else
  {
    // 传感器错误状�?
  }
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* Configure the System Power */
  SystemPower_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_UART5_Init();
  MX_USART1_UART_Init();
  MX_I2C1_Init();
  MX_USART3_UART_Init();
  MX_TIM3_Init();
  MX_I2C2_Init();
  /* USER CODE BEGIN 2 */
  
    /*=========================================================================
     * UART中断配置
     *========================================================================*/
    
    // UART5（WiFi模块）中断配�?
    HAL_UART_Receive_IT(&huart5, RecvBuf5, sizeof(RecvBuf5));  // 启动接收中断
    __HAL_UART_ENABLE_IT(&huart5, UART_IT_IDLE);               // 使能空闲中断
    
    // UART1（调试串口）中断配置
    HAL_UART_Receive_IT(&huart1, RecvBuf1, sizeof(RecvBuf1));  // 启动接收中断
    __HAL_UART_ENABLE_IT(&huart1, UART_IT_IDLE);               // 使能空闲中断
    
    /*=========================================================================
     * 传感器模块初始化
     *========================================================================*/
    
    // TPM-300A空气质量传感器初始化（UART3, PC11-RX, 9600bps�?
    extern uint8_t TPM300A_RxByte;
    TPM300A_Init();
    
    // �?查UART3硬件状�?�（调试信息�?
    u1_printf("[DEBUG] UART3 State: %d (1=READY)\r\n", huart3.gState);
    u1_printf("[DEBUG] Starting UART3 RX interrupt...\r\n");
    
    // 启动UART3单字节接收中断（用于接收传感器数据）
    HAL_StatusTypeDef uart_status = HAL_UART_Receive_IT(&huart3, &TPM300A_RxByte, 1);
    u1_printf("[DEBUG] HAL_UART_Receive_IT result: %d (0=OK)\r\n", uart_status);
    u1_printf("[INIT] TPM-300A initialized on USART3 (PC11-RX)\r\n");
    
    // OLED显示屏初始化（软件I2C: PB14=SDA, PB13=SCL�?
    // 采用�?单初始化方式（参考Mod017_TPM300A，无连接�?查）
    u1_printf("[INIT] Initializing OLED display on PB13(SCL)/PB14(SDA)...\r\n");
    InitOled();          // 硬件初始�?
    u1_printf("[OLED] Hardware initialized\r\n");
    InitOledDisp();      // 清屏初始�?
    u1_printf("[INIT] OLED display ready\r\n");
    
    // WiFi配置将在RTOS任务中执行（避免阻塞启动流程�?
    u1_printf("[INIT] WiFi configuration will be done in RTOS task...\r\n");
    
    // MQ2烟雾传感器初始化（PB9数字输入模式�?
    u1_printf("[DEBUG] Before MQ2_Init\r\n");
    MQ2_Init(&hmq2);
    u1_printf("[DEBUG] After MQ2_Init\r\n");
    u1_printf("[MQ2] Init done. Using PB9 (Digital Output Mode)\r\n");
    
    // 测试MQ2 GPIO配置（立即读取引脚状态）
    u1_printf("\r\n=== MQ2 GPIO Configuration Test ===\r\n");
    GPIO_PinState pb9_state = HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9);
    u1_printf("PB9 Initial State: %d (0=LOW/SMOKE, 1=HIGH/CLEAN)\r\n", pb9_state);
    u1_printf("Expected: 1 (HIGH) when no smoke detected\r\n");
    u1_printf("====================================\r\n\r\n");

    /*=========================================================================
     * GPIO输出初始�?
     *========================================================================*/
    
    // 初始化指示灯和警报灯状�?�（无烟雾初始状态）
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_4, GPIO_PIN_SET);    // PC4=高电平（指示正常�?
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,1);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET);  // PA7=低电平（警报灯灭�?
    
    // 初始化时打开通风系统（PC6�?
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_SET);
    u1_printf("[INIT] Fan turned ON (PC6=HIGH)\r\n");
    
    // 初始化全�?状�?�变�?
    smoke_detected = 0;  // 初始状�?�：无烟�?
    pc4_state = 1;       // PC4初始为高电平
    pa7_state = 0;       // PA7初始为低电平
    u1_printf("[INIT] Initial state: PC4=HIGH, PA7=LOW (No smoke)\r\n");

  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();  /* Call init function for freertos objects (in freertos.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();
  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
    while (1)
    {
        /* 
         * ⚠️ 重要：此循环永不执行�?
         * 
         * 原因�?
         * - osKernelStart()启动RTOS调度器后不会返回
         * - CPU控制权完全交给FreeRTOS任务调度�?
         * 
         * �?有业务�?�辑实现位置�?
         * - 文件：app_freertos.c
         * - 函数：StartDefaultTask()
         * - 任务栈：8KB�?2048 * 4字节�?
         */
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = RCC_MSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_0;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
  RCC_OscInitStruct.PLL.PLLMBOOST = RCC_PLLMBOOST_DIV4;
  RCC_OscInitStruct.PLL.PLLM = 3;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = 2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  RCC_OscInitStruct.PLL.PLLR = 1;
  RCC_OscInitStruct.PLL.PLLRGE = RCC_PLLVCIRANGE_1;
  RCC_OscInitStruct.PLL.PLLFRACN = 0;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2
                              |RCC_CLOCKTYPE_PCLK3;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB3CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief Power Configuration
  * @retval None
  */
static void SystemPower_Config(void)
{

  /*
   * Disable the internal Pull-Up in Dead Battery pins of UCPD peripheral
   */
  HAL_PWREx_DisableUCPDDeadBattery();
/* USER CODE BEGIN PWR */
/* USER CODE END PWR */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM15 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM15) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
