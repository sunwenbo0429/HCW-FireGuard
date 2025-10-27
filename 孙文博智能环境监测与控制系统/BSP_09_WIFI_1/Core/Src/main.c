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
#include "i2c.h"
#include "icache.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "wifi.h"
#include "string.h"
#include "sht20.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
extern volatile int u5_rx_flag;
extern int u5_rx_len;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void SystemPower_Config(void);
/* USER CODE BEGIN PFP */
int extractLastField(const char *mqttStr, char *result, int maxLen);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
uint8_t RecvBuf[2048];
uint8_t tem_flag=0;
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
  MX_ICACHE_Init();
  MX_UART5_Init();
  MX_USART1_UART_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
	//�?启接收中断并接收信息
	HAL_UART_Receive_IT(&huart5, RecvBuf,sizeof(RecvBuf));	
  	//�?启空闲中�?
	__HAL_UART_ENABLE_IT(&huart5,UART_IT_IDLE);
	//WIFI初始�?
	//将ESP8266设置成STA模式-AT指令：AT+CWMODE=1
	if(wifi_config("AT+CWMODE=1",100)==0)
		u1_printf("STA Init succe....\n");
	
	//设置ESP8266为不自动连接AP模式(AT+CWAUTOCONN=0)
	if(wifi_config("AT+CWAUTOCONN=0",100)==0)
		u1_printf("AUTOCONN succe\n");
	
	//连接热点(AT+CWJAP="热点�?","热点密码")
	if(wifi_connect("GGGouw","12345678")==0)
		u1_printf("wifi connect succe\n");
	//设置MQTT的用户名和密�?
	if(wifi_setMQTT()==0)
		u1_printf("setMQTT succe\n");
	//wifi_config("AT+MQTTKEEPALIVE=0,60", 100); // 配置心跳为60秒
	//连接MQTT
	if(wifi_connecMQTT("broker.hivemq.com",1883)==0)
		u1_printf("MQTT connect succe\n");
	
	//设置ESP8266为�?�传模式
	//if(wifi_config("AT+CIPMODE=1",100)==0)
		//u1_printf("CIPMODE succes\n");
	
	//�?启数据传�?
//	if(wifi_config("AT+CIPSEND",100)==0)
	//	u1_printf("TCP send beign\n");
	
	int i=0;
	uint8_t buf[64];
	//定义两个用来保存温湿度数字量的变�?
	uint16_t tem_dig,hum_dig;
	//订阅主题“aaa�?
	MQTTrecv("aaa");
	//wifi_config("AT+MQTTSUB=0,\"aaa\",1",100);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		
		//获取温湿度的数字�?
		
		
		if(tem_flag==1)
		{
			tem_dig=Get_Hum_Tem_Digital(TEM_CMD);
			hum_dig=Get_Hum_Tem_Digital(HUM_CMD);
			//将温湿度转化成模拟量并发送到服务�?
			SHT20_tem_printf(tem_dig);
			HAL_Delay(3000);
			SHT20_hum_printf(hum_dig);
			HAL_Delay(1000);
		}
		u1_printf(".......................................\n");
		u1_printf("Recvbuf:%s\n",RecvBuf);
		extractLastField((char *)RecvBuf,(char*)buf,sizeof(buf));
		
		memset(RecvBuf, 0, sizeof(RecvBuf)); // 及时清空，避免残留数据干扰
		u1_printf("buf:%s\n",buf);
		//u5_printf("u5 send:%d\n",i++);
		if(u5_rx_flag==1)
		{
			u1_printf(".......................................\n");
			u1_printf("u5 recv :%s",buf);
			u1_printf("Received: [%s], Length: %d\n", buf, strlen((char*)buf));
			buf[strlen((char*)buf)-2]='\0';
			u1_printf("Received: [%s], Length: %d\n", buf, strlen((char*)buf));
			if(strcmp((char*)buf,"FANON")==0)
			{
				u1_printf("111111\n");
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_6,1);
			}
			else if (strcmp((char*)buf,"FANOFF")==0)
			{
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_6,0);
			}
			else if(strcmp((char*)buf,"TEMOFF")==0)
			{
				tem_flag=0;
			}
			else if(strcmp((char*)buf,"TEMON")==0)
			{
				tem_flag=1;
			}
			else if (strcmp((char*)buf,"BEEPON")==0)
			{
				HAL_GPIO_WritePin(GPIOA,GPIO_PIN_15,1);
			}
			else if (strcmp((char*)buf,"BEEPOFF")==0)
			{
				HAL_GPIO_WritePin(GPIOA,GPIO_PIN_15,0);
			}
			else if (strcmp((char*)buf,"LEDON")==0)
			{
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_3,1);
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,1);
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,1);
			}
			else if (strcmp((char*)buf,"LEDOFF")==0)
			{
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_3,0);
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,0);
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,0);
			}
			else if (strcmp((char*)buf,"MOTON")==0)
			{
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_7,1);
			}
			else if (strcmp((char*)buf,"MOTOFF")==0)
			{
				HAL_GPIO_WritePin(GPIOC,GPIO_PIN_7,0);
			}
			
			u5_rx_flag=0;
			memset(RecvBuf,0,sizeof(RecvBuf));
			memset(buf,0,sizeof(buf));
		}
		HAL_Delay(3000);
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
	/**
 * @brief 从MQTT订阅接收字符串中提取�?后一个字段（例如fan1�?
 * @param mqttStr  输入的MQTT接收字符串，格式�?"+MQTTSUBRECV:0,"aaa",5,fan1"
 * @param result   输出参数，用于存储提取到的最后一个字�?
 * @param maxLen   result缓冲区的�?大长度，�?包含字符串结束符'\0'
 * @return int     0表示成功，负数表示错误：
 *                 -1：输入参数无效（空指针或缓冲区长�?<=0�?
 *                 -2：未找到逗号，字符串格式错误
 *                 -3：结果缓冲区空间不足，无法存储提取的字段
 */
int extractLastField(const char *mqttStr, char *result, int maxLen) {
    // 1. �?查输入参数的有效�?
    // 如果输入字符串为空�?�结果缓冲区为空，或缓冲区长度小于等�?0，返回错�?
    if (mqttStr == NULL || result == NULL || maxLen <= 0) {
        return -1;
    }

    // 2. 查找字符串中�?后一个�?�号的位�?
    // strrchr函数从字符串末尾�?始查找指定字符（此处�?','），返回其地�?
    const char *lastComma = strrchr(mqttStr, ',');
    // 如果未找到�?�号，说明字符串格式不符合预期，返回错误
    if (lastComma == NULL) {
        return -2; // 未找到�?�号，格式错�?
    }

    // 3. 定位到目标字段的起始位置
    // �?后一个�?�号的下�?个字符就是我们需要提取的字段的第�?个字�?
    const char *fieldStart = lastComma + 1;

    // 4. �?查结果缓冲区是否足够容纳提取的字�?
    // 计算目标字段的长度（不包含结束符�?
    int fieldLen = strlen(fieldStart);
    // 如果字段长度大于等于缓冲区最大长度（�?预留1字节给结束符），返回错误
    if (fieldLen >= maxLen) {
        return -3; // 结果缓冲区不�?
    }

    // 5. 复制字段内容到结果缓冲区
    // strncpy确保不会超出缓冲区长度，�?多复制fieldLen个字�?
    strncpy(result, fieldStart, fieldLen);
    // 手动添加字符串结束符，确保字符串完整
    result[fieldLen] = '\0';

    // 6. 提取成功，返�?0
    return 0;
}
/* USER CODE END 4 */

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
