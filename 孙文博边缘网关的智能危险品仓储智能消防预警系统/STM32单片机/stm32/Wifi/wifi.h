/**
  ******************************************************************************
  * @file    wifi.h
  * @brief   ESP8266 WiFi模块驱动头文件
  * @details 提供ESP8266模块的配置、连接、数据发送等功能
  *          使用UART5与ESP8266通信，波特率115200
  * @version V2.0
  * @date    2025-01-21
  ******************************************************************************
  * @attention
  * 
  * 硬件连接：
  *   - UART5_TX (PD2)  -> ESP8266 RX
  *   - UART5_RX (PC12) -> ESP8266 TX
  *   - 波特率: 115200
  *   - 数据位: 8
  *   - 停止位: 1
  *   - 校验位: 无
  * 
  * 使用说明：
  *   1. 调用wifi_config设置WiFi模式
  *   2. 调用wifi_connect连接WiFi热点
  *   3. 调用wifi_connecTCP连接TCP服务器
  *   4. 使用u5_printf直接发送数据（透传模式）
  * 
  ******************************************************************************
  */

#ifndef _WIFI_H_
#define _WIFI_H_

/*=============================================================================
 * 头文件包含
 *============================================================================*/
#include "stdio.h"
#include "usart.h"
#include "string.h"

/*=============================================================================
 * 全局变量声明
 *============================================================================*/

/**
 * @brief UART5接收缓冲区
 * @details 用于串口5空闲中断和接收中断接收ESP8266返回的数据
 *          缓冲区大小为2048字节
 */
extern uint8_t RecvBuf5[2048];

/*=============================================================================
 * 函数声明
 *============================================================================*/

/**
 * @brief 配置ESP8266模块
 * @param cmd   AT指令字符串（例如："AT+CWMODE=1"）
 * @param time  超时时间（单位：10ms，例如100表示1秒超时）
 * @return uint32_t 
 *         - 0: 配置成功（收到"OK"或"SEND OK"）
 *         - 1: 配置失败（超时或收到"ERROR"）
 * @note 
 *   - 本函数会等待ESP8266返回响应
 *   - 超时时间应根据命令类型调整（复杂命令需要更长时间）
 *   - 使用RTOS时，本函数会调用osDelay而不是HAL_Delay
 * @example
 *   wifi_config("AT+CWMODE=1", 100);  // 设置为Station模式，超时1秒
 */
uint32_t wifi_config(char *cmd, uint16_t time);

/**
 * @brief 连接WiFi热点
 * @param ssid      WiFi名称（SSID）
 * @param password  WiFi密码
 * @return uint32_t 
 *         - 0: 连接成功
 *         - 1: 连接失败
 * @note 
 *   - 连接过程可能需要10-30秒
 *   - 连接成功后会自动获取IP地址
 *   - 建议在RTOS任务中调用，避免阻塞
 * @example
 *   wifi_connect("MyWiFi", "12345678");
 */
uint32_t wifi_connect(char *ssid, char *password);

/**
 * @brief 连接TCP服务器
 * @param IP    服务器IP地址（例如："192.168.1.100"）
 * @param Port  服务器端口号（例如：8888）
 * @return uint32_t 
 *         - 0: 连接成功
 *         - 1: 连接失败
 * @note 
 *   - 连接前必须先连接WiFi热点
 *   - 连接成功后，使用透传模式发送数据
 *   - 断开连接需要发送"+++"退出透传模式
 * @example
 *   wifi_connecTCP("192.168.1.100", 8888);
 */
uint32_t wifi_connecTCP(char *IP, int Port);

/**
 * @brief 发送TCP数据（透传模式）
 * @param data  要发送的数据字符串
 * @return uint32_t 
 *         - 0: 发送成功
 *         - 1: 发送失败
 * @note 
 *   - 使用前必须先调用wifi_config("AT+CIPSEND", 100)进入透传模式
 *   - 透传模式下，所有数据会直接发送到TCP服务器
 *   - 推荐使用u5_printf直接发送数据（更简洁）
 * @deprecated 建议使用u5_printf()替代，更加简洁高效
 * @example
 *   TCP_send("Hello Server");
 */
uint32_t TCP_send(char *data);

/**
 * @brief WiFi硬件诊断函数
 * @details 检查UART5的配置和状态，用于排查通信问题
 * @note 调试用函数，会输出详细的硬件状态信息到UART1
 */
void WiFi_TestHardware(void);

/**
 * @brief 发送测试AT命令
 * @details 发送"AT"命令测试ESP8266通信是否正常
 * @note 调试用函数，会输出响应信息到UART1
 */
void WiFi_SendTestAT(void);

#endif /* _WIFI_H_ */