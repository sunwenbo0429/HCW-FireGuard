/**
  ******************************************************************************
  * @file    oled.h
  * @brief   OLED显示屏驱动头文件（软件I2C实现）
  * @details 128x64点阵OLED显示屏，使用SSD1306控制器
  *          采用软件I2C方式通信，支持8x16和6x8两种字体
  * @version V1.1
  * @date    2025-01-21
  ******************************************************************************
  * @attention
  * 
  * 硬件连接：
  *   - SCL (PB13) -> OLED SCL (时钟线)
  *   - SDA (PB14) -> OLED SDA (数据线)
  *   - VCC: 3.3V 或 5V
  *   - GND: 地
  * 
  * 显示特性：
  *   - 分辨率: 128 x 64 像素
  *   - 显示颜色: 单色（蓝色或白色）
  *   - 控制器: SSD1306
  *   - 通信方式: 软件I2C
  *   - I2C地址: 0x78 (写) / 0x79 (读)
  * 
  * 坐标系统：
  *   - X坐标: 0-127 (列，横向)
  *   - Y坐标: 0-7 (页，纵向，每页8像素)
  *   - 原点(0,0): 左上角
  * 
  * 使用示例：
  *   InitOled();                                    // 硬件初始化
  *   InitOledDisp();                                // 清屏初始化
  *   OledShowString(0, 0, "Hello", OLED_FONT_8X16); // 显示字符串
  *   OledShowNum(0, 2, 1234, 4);                    // 显示数字
  * 
  ******************************************************************************
  */

#ifndef _OLED_H_
#define _OLED_H_

/*=============================================================================
 * 头文件包含
 *============================================================================*/
#include "main.h"

/*=============================================================================
 * 字体大小定义
 *============================================================================*/

/**
 * @brief 8x16点阵字体（推荐）
 * @details 字符宽度8像素，高度16像素，占用2页
 *          适合显示标题和重要信息
 */
#define OLED_FONT_8X16  2

/**
 * @brief 6x8点阵字体（小字体）
 * @details 字符宽度6像素，高度8像素，占用1页
 *          适合显示大量文本信息
 */
#define OLED_FONT_6X8   1

/*=============================================================================
 * GPIO引脚定义（软件I2C）
 *============================================================================*/

/**
 * @brief OLED数据线引脚（SDA）
 */
#define OLED_SDA_PIN    GPIO_PIN_14
#define OLED_SDA_PORT   GPIOB

/**
 * @brief OLED时钟线引脚（SCL）
 */
#define OLED_SCL_PIN    GPIO_PIN_13
#define OLED_SCL_PORT   GPIOB

/*=============================================================================
 * I2C控制宏
 *============================================================================*/

/** @brief 数据线SDA置高电平 */
#define OLED_SDA_HIGH() HAL_GPIO_WritePin(OLED_SDA_PORT, OLED_SDA_PIN, GPIO_PIN_SET)

/** @brief 数据线SDA置低电平 */
#define OLED_SDA_LOW()  HAL_GPIO_WritePin(OLED_SDA_PORT, OLED_SDA_PIN, GPIO_PIN_RESET)

/** @brief 时钟线SCL置高电平 */
#define OLED_SCL_HIGH() HAL_GPIO_WritePin(OLED_SCL_PORT, OLED_SCL_PIN, GPIO_PIN_SET)

/** @brief 时钟线SCL置低电平 */
#define OLED_SCL_LOW()  HAL_GPIO_WritePin(OLED_SCL_PORT, OLED_SCL_PIN, GPIO_PIN_RESET)

/*=============================================================================
 * 基础函数声明
 *============================================================================*/

/**
 * @brief 微秒级延时函数
 * @param us 延时时间（微秒）
 * @note 用于I2C时序控制，精度要求不高
 */
void OLED_DelayUs(uint32_t us);

/**
 * @brief OLED硬件初始化
 * @details 
 *   - 初始化GPIO为输出模式
 *   - 初始化OLED控制器（SSD1306）
 *   - 设置显示参数（对比度、扫描方向等）
 * @note 上电后必须首先调用此函数
 */
void InitOled(void);

/**
 * @brief OLED显示初始化（清屏）
 * @details 清空显示内容，准备开始显示
 * @note 在InitOled()之后调用
 */
void InitOledDisp(void);

/**
 * @brief 检查OLED连接状态
 * @return uint8_t 
 *         - 1: 连接正常
 *         - 0: 连接失败或无响应
 * @note 调试用函数，可用于排查硬件连接问题
 */
uint8_t OLED_CheckConnection(void);

/*=============================================================================
 * 显示函数声明
 *============================================================================*/

/**
 * @brief 在指定位置显示字符串
 * @param x        X坐标（0-127，像素列）
 * @param y        Y坐标（0-7，页）
 * @param ch       要显示的字符串（ASCII）
 * @param TextSize 字体大小（OLED_FONT_8X16 或 OLED_FONT_6X8）
 * @note 
 *   - 超出屏幕范围的内容不会显示
 *   - 支持显示：数字、字母、常用符号
 *   - 不支持中文字符（需要自定义字库）
 * @example
 *   OledShowString(0, 0, "Temp:25C", OLED_FONT_8X16);
 */
void OledShowString(uint8_t x, uint8_t y, uint8_t ch[], uint8_t TextSize);

/**
 * @brief 显示中文字符（需要字库）
 * @param x     X坐标
 * @param y     Y坐标
 * @param index 中文字符索引（在字库数组中的位置）
 * @note 需要预先定义中文字库数组
 */
void OledShowCN(uint8_t x, uint8_t y, uint8_t index);

/**
 * @brief 显示数字
 * @param x   X坐标
 * @param y   Y坐标
 * @param num 要显示的数字
 * @param len 显示长度（位数）
 * @note 
 *   - 自动补零显示
 *   - 使用8x16字体
 * @example
 *   OledShowNum(0, 2, 123, 4);  // 显示 "0123"
 */
void OledShowNum(uint8_t x, uint8_t y, uint32_t num, uint8_t len);

/**
 * @brief 全屏填充
 * @param fill_Data 填充数据（0x00=全黑，0xFF=全亮）
 * @note 用于清屏或测试显示
 */
void OledFill(uint8_t fill_Data);

/*=============================================================================
 * 应用层函数
 *============================================================================*/

/**
 * @brief 显示温湿度数据
 * @param temp 温度值（°C）
 * @param hum  湿度值（%RH）
 */
void OLED_DisplayTempHum(float temp, float hum);

/**
 * @brief 显示所有传感器数据
 * @param temp  温度值（°C）
 * @param hum   湿度值（%RH）
 * @param tvoc  TVOC值（mg/m³）
 * @param smoke 烟雾状态（1=有烟雾，0=无）
 */
void OLED_DisplaySensorData(float temp, float hum, float tvoc, uint8_t smoke);

/**
 * @brief 显示测试图片
 * @note 调试用函数
 */
void OledDisplayTestPic(void);

/**
 * @brief 显示测试信息
 * @note 调试用函数
 */
void TestOledDisp(void);

#endif /* _OLED_H_ */


