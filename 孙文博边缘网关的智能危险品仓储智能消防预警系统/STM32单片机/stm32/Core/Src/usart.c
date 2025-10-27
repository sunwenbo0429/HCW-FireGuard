/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.c
  * @brief   This file provides code for the configuration
  *          of the USART instances.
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
#include "usart.h"

/* USER CODE BEGIN 0 */
#include "cmsis_os2.h"  // For osDelay() and osKernelGetTickCount() - RTOS functions
#include "tpm300a.h"  // TPM-300A air quality sensor driver
/* USER CODE END 0 */

UART_HandleTypeDef huart5;
UART_HandleTypeDef huart1;
UART_HandleTypeDef huart3;

/* UART5 init function */
void MX_UART5_Init(void)
{

  /* USER CODE BEGIN UART5_Init 0 */

  /* USER CODE END UART5_Init 0 */

  /* USER CODE BEGIN UART5_Init 1 */

  /* USER CODE END UART5_Init 1 */
  huart5.Instance = UART5;
  huart5.Init.BaudRate = 115200;
  huart5.Init.WordLength = UART_WORDLENGTH_8B;
  huart5.Init.StopBits = UART_STOPBITS_1;
  huart5.Init.Parity = UART_PARITY_NONE;
  huart5.Init.Mode = UART_MODE_TX_RX;
  huart5.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart5.Init.OverSampling = UART_OVERSAMPLING_16;
  huart5.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart5.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart5.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart5) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart5, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart5, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart5) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART5_Init 2 */

  /* USER CODE END UART5_Init 2 */

}
/* USART1 init function */

void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}
/* USART3 init function */

void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 9600;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  huart3.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart3.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart3.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart3, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart3, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

void HAL_UART_MspInit(UART_HandleTypeDef* uartHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};
  if(uartHandle->Instance==UART5)
  {
  /* USER CODE BEGIN UART5_MspInit 0 */

  /* USER CODE END UART5_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_UART5;
    PeriphClkInit.Uart5ClockSelection = RCC_UART5CLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
      Error_Handler();
    }

    /* UART5 clock enable */
    __HAL_RCC_UART5_CLK_ENABLE();

    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOD_CLK_ENABLE();
    /**UART5 GPIO Configuration
    PC12     ------> UART5_TX
    PD2     ------> UART5_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_12;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF8_UART5;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF8_UART5;
    HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

    /* UART5 interrupt Init */
    HAL_NVIC_SetPriority(UART5_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(UART5_IRQn);
  /* USER CODE BEGIN UART5_MspInit 1 */

  /* USER CODE END UART5_MspInit 1 */
  }
  else if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspInit 0 */

  /* USER CODE END USART1_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART1;
    PeriphClkInit.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK2;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
      Error_Handler();
    }

    /* USART1 clock enable */
    __HAL_RCC_USART1_CLK_ENABLE();

    __HAL_RCC_GPIOA_CLK_ENABLE();
    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_9|GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART1;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

    /* USART1 interrupt Init */
    HAL_NVIC_SetPriority(USART1_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspInit 1 */

  /* USER CODE END USART1_MspInit 1 */
  }
  else if(uartHandle->Instance==USART3)
  {
  /* USER CODE BEGIN USART3_MspInit 0 */

  /* USER CODE END USART3_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USART3;
    PeriphClkInit.Usart3ClockSelection = RCC_USART3CLKSOURCE_PCLK1;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
      Error_Handler();
    }

    /* USART3 clock enable */
    __HAL_RCC_USART3_CLK_ENABLE();

    __HAL_RCC_GPIOB_CLK_ENABLE();
    __HAL_RCC_GPIOC_CLK_ENABLE();
    /**USART3 GPIO Configuration
    PB10     ------> USART3_TX
    PC11     ------> USART3_RX
    */
    GPIO_InitStruct.Pin = GPIO_PIN_10;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART3;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = GPIO_PIN_11;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    GPIO_InitStruct.Alternate = GPIO_AF7_USART3;
    HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

    /* USART3 interrupt Init */
    HAL_NVIC_SetPriority(USART3_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(USART3_IRQn);
  /* USER CODE BEGIN USART3_MspInit 1 */

  /* USER CODE END USART3_MspInit 1 */
  }
}

void HAL_UART_MspDeInit(UART_HandleTypeDef* uartHandle)
{

  if(uartHandle->Instance==UART5)
  {
  /* USER CODE BEGIN UART5_MspDeInit 0 */

  /* USER CODE END UART5_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_UART5_CLK_DISABLE();

    /**UART5 GPIO Configuration
    PC12     ------> UART5_TX
    PD2     ------> UART5_RX
    */
    HAL_GPIO_DeInit(GPIOC, GPIO_PIN_12);

    HAL_GPIO_DeInit(GPIOD, GPIO_PIN_2);

    /* UART5 interrupt Deinit */
    HAL_NVIC_DisableIRQ(UART5_IRQn);
  /* USER CODE BEGIN UART5_MspDeInit 1 */

  /* USER CODE END UART5_MspDeInit 1 */
  }
  else if(uartHandle->Instance==USART1)
  {
  /* USER CODE BEGIN USART1_MspDeInit 0 */

  /* USER CODE END USART1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART1_CLK_DISABLE();

    /**USART1 GPIO Configuration
    PA9     ------> USART1_TX
    PA10     ------> USART1_RX
    */
    HAL_GPIO_DeInit(GPIOA, GPIO_PIN_9|GPIO_PIN_10);

    /* USART1 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART1_IRQn);
  /* USER CODE BEGIN USART1_MspDeInit 1 */

  /* USER CODE END USART1_MspDeInit 1 */
  }
  else if(uartHandle->Instance==USART3)
  {
  /* USER CODE BEGIN USART3_MspDeInit 0 */

  /* USER CODE END USART3_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_USART3_CLK_DISABLE();

    /**USART3 GPIO Configuration
    PB10     ------> USART3_TX
    PC11     ------> USART3_RX
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_10);

    HAL_GPIO_DeInit(GPIOC, GPIO_PIN_11);

    /* USART3 interrupt Deinit */
    HAL_NVIC_DisableIRQ(USART3_IRQn);
  /* USER CODE BEGIN USART3_MspDeInit 1 */

  /* USER CODE END USART3_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */
// Separate buffers for each UART to avoid race conditions in RTOS
uint8_t USART1_TxBuff[1024];  // For u1_printf (debug output)
uint8_t USART5_TxBuff[1024];  // For u5_printf (WiFi output)

//����ͬ�Ĵ��ڷ�������
void TransByte(UART_HandleTypeDef *huartx,uint8_t ch)
{
  //��ⷢ�ͻ������Ƿ����㷢�͵�����???????
   while(!(huartx->Instance->ISR & (1<<7))){}
      huartx->Instance->TDR = ch;
}

//���������� ...
// ��printf�ĺ���, ���Ĳ�������ʱ�仯��,���Ŵ�ӡ%�ĸ�ʽԽ��,����Խ��
// printf("%s %d %x\n",ch,numd.numx,);
void u1_printf(char *fmt,...)
{
    //1. �������ı���
    va_list ap;
  //2. ���ڳ�ʼ��һ�� va_list �������Ա��ڿɱ���������з��ʿɱ������Ĳ�����???????
  //����1: ���ʿɱ����������???????(���� va_list����)
  //����2: �ɱ�����б�֮ǰ�����һ����֪�Ĺ̶�����
  va_start(ap,fmt);
  //3. ����������ʽ ��ʽ�����������???????
  // fmt = "�ַ���"     ap ����������
  // fmt = "%s  %d  %x"   ap = ch,numd,numx ָ����ʽ -> "\"hello\",10,0x32"
  vsprintf((char *)USART1_TxBuff,fmt,ap);  // Use dedicated buffer for USART1
  //4. �ͷ� va_list����
  va_end(ap);

  //���������ʵ�ʳ���???????
  uint32_t length = strlen((char *)USART1_TxBuff);
  
  // Use HAL_UART_Transmit for atomic transmission (RTOS-safe)
  HAL_UART_Transmit(&huart1, USART1_TxBuff, length, 1000);
}

void u5_printf(char *fmt,...)
{
   //1. �������ı���
    va_list ap;
  //2. ���ڳ�ʼ��һ�� va_list �������Ա��ڿɱ���������з��ʿɱ������Ĳ�����???????
  //����1: ���ʿɱ����������???????(���� va_list����)
  //����2: �ɱ�����б�֮ǰ�����һ����֪�Ĺ̶�����
  va_start(ap,fmt);
  //3. ����������ʽ ��ʽ�����������???????
  // fmt = "�ַ���"     ap ����������
  // fmt = "%s  %d  %x"   ap = ch,numd,numx ָ����ʽ -> "\"hello\",10,0x32"
  vsprintf((char *)USART5_TxBuff,fmt,ap);  // Use dedicated buffer for USART5
  //4. �ͷ� va_list����
  va_end(ap);

  //���������ʵ�ʳ���???????
  uint32_t length = strlen((char *)USART5_TxBuff);
  
  // Use HAL_UART_Transmit for atomic transmission (RTOS-safe)
  HAL_UART_Transmit(&huart5, USART5_TxBuff, length, 1000);
}

/**
 * @brief Test UART5 (WiFi module) hardware
 * @retval None
 */
void WiFi_TestHardware(void)
{
    extern uint8_t RecvBuf5[2048];
    
    u1_printf("\r\n=== UART5 (WiFi) Hardware Check ===\r\n");
    
    // Check if UART5 is enabled
    if(__HAL_UART_GET_FLAG(&huart5, UART_FLAG_REACK))
    {
        u1_printf("�??? UART5 RX is enabled\r\n");
    }
    else
    {
        u1_printf("�??? UART5 RX is DISABLED!\r\n");
    }
    
    // Check idle interrupt enable
    if(__HAL_UART_GET_IT_SOURCE(&huart5, UART_IT_IDLE))
    {
        u1_printf("�??? IDLE Interrupt is enabled\r\n");
    }
    else
    {
        u1_printf("�??? IDLE Interrupt is DISABLED!\r\n");
    }
    
    // Check NVIC
    if(NVIC_GetEnableIRQ(UART5_IRQn))
    {
        u1_printf("�??? NVIC UART5_IRQn is enabled\r\n");
    }
    else
    {
        u1_printf("�??? NVIC UART5_IRQn is DISABLED!\r\n");
    }
    
    // Print priority
    uint32_t priority = NVIC_GetPriority(UART5_IRQn);
    u1_printf("UART5 IRQ Priority: %lu\r\n", priority);
    
    // Check GPIO pins
    GPIO_PinState tx_state = HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_12);  // TX pin
    GPIO_PinState rx_state = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_2);   // RX pin
    u1_printf("PC12 (TX) State: %s\r\n", tx_state ? "HIGH" : "LOW");
    u1_printf("PD2 (RX) State: %s\r\n", rx_state ? "HIGH" : "LOW");
    
    // Check RecvBuf5 content
    u1_printf("RecvBuf5 length: %d\r\n", strlen((char *)RecvBuf5));
    if(strlen((char *)RecvBuf5) > 0)
    {
        u1_printf("RecvBuf5 content: %s\r\n", (char *)RecvBuf5);
    }
    
    u1_printf("=== Hardware Check Complete ===\r\n\r\n");
}

/**
 * @brief Send AT test command to WiFi module
 * @retval None
 * @note This function is called from RTOS task, so it uses osDelay() instead of HAL_Delay()
 */
void WiFi_SendTestAT(void)
{
    extern uint8_t RecvBuf5[2048];
    
    memset(RecvBuf5, 0, sizeof(RecvBuf5));
    
    u1_printf("\r\n=== WiFi AT Test ===\r\n");
    u1_printf("Sending: AT\\r\\n\r\n");
    u5_printf("AT\r\n");
    
    osDelay(500);  // Wait for response (use osDelay in RTOS task)
    
    u1_printf("RecvBuf5 length: %d\r\n", strlen((char *)RecvBuf5));
    if(strlen((char *)RecvBuf5) > 0)
    {
        u1_printf("Response: %s\r\n", (char *)RecvBuf5);
    }
    else
    {
        u1_printf("�??? NO RESPONSE! Check:\r\n");
        u1_printf("  1. WiFi module power supply\r\n");
        u1_printf("  2. UART5 connections (PC12=TX, PD2=RX)\r\n");
        u1_printf("  3. Baud rate (current: 115200)\r\n");
        u1_printf("  4. WiFi module EN pin (should be HIGH)\r\n");
    }
    u1_printf("=== AT Test Complete ===\r\n\r\n");
}

/**
 * @brief UART Receive Complete Callback
 * @param huart: UART handle
 * @retval None
 * @note This function is called from interrupt context when a byte is received
 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    extern uint8_t TPM300A_RxByte;
    extern void u1_printf(char *fmt,...);
    static uint32_t callback_count = 0;
    
    if(huart->Instance == USART3)
    {
        callback_count++;
        
        // Debug: show callback is working
        if(callback_count % 20 == 1)  // Show every 20 callbacks
        {
            u1_printf("[UART3 CB] Callback #%u, byte=0x%02X\r\n", callback_count, TPM300A_RxByte);
        }
        
        // Parse the received byte for TPM-300A sensor
        TPM300A_ParseByte(TPM300A_RxByte);
        
        // Continue receiving next byte
        HAL_StatusTypeDef status = HAL_UART_Receive_IT(&huart3, &TPM300A_RxByte, 1);
        if(status != HAL_OK && callback_count % 20 == 1)
        {
            u1_printf("[UART3 CB] ERROR: Re-enable RX failed! Status=%d\r\n", status);
        }
    }
}
/* USER CODE END 1 */
