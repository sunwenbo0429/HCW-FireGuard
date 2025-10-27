#include "sht20.h"
#include "main.h"
#include "wifi.h"
#include "cmsis_os2.h"  // For osDelay() - RTOS delay function
char tem_hum_val[20];
/*
 * 函数名：SHT20_Get_Data
 * 功能：读取SHT20温度、湿度传感器采集到的数据（数字量）
 * 参数：温度数据寄存器的地址/或湿度数据寄存器的地址
 * 返回值：读取到的SHT20传感器的值
 */
uint32_t SHT20_Get_Data(uint8_t register_t)
{
	uint16_t data;
	uint8_t buf[2]={0x00, 0x00};
	// 向从机发送写权限寻址信号+8位寄存器地址
	HAL_I2C_Master_Transmit(&hi2c1, SHT20_ADDRESS_W, &register_t, 1, 5);
	
	// 向从机发送写权限寻址信号和8位寄存器地址后，开始读取数据
	HAL_I2C_Master_Receive(&hi2c1, SHT20_ADDRESS_R, buf, 2, 100);
	
	data=(buf[0]<<8 | buf[1]);
	
	return data;
}
 
/*
 * 函数名：SHT20_Digital_to_Analog
 * 功能：温湿度数字量转换为模拟量并串口显示
 * 参数：tem_digital：温度数字量    hum_digital：湿度数字量
 * 返回值：无
 */
void SHT20_Digital_to_Analog(uint16_t temp_digital,uint16_t hum_digital)
{
	float tem_analog, hum_analog;
	
	tem_analog = temp_digital * 175.72 / 65536.0 - 46.85;
	hum_analog = hum_digital * 125.0 / 65536.0 - 6.0;
	u1_printf("TEM=%.2f, HUM=%.2f",tem_analog,hum_analog);
	
	// Send to WiFi (format: TEM=xx.xx, HUM=xx.xx)
	u5_printf("TEM=%.2f, HUM=%.2f\n",tem_analog,hum_analog);
	osDelay(100);  // Wait for ESP8266 to process the data
	// Check alarm conditions (don't send alarm via WiFi here, handled separately)
	if(tem_analog>45)
	{
		u5_printf("Alarm Alarm tem > 45°C\n");
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,1);
			HAL_GPIO_WritePin(GPIOC,GPIO_PIN_7,1);
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_12,1);
			HAL_GPIO_WritePin(GPIOA,GPIO_PIN_15,1);
			HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,0);
	}	
	else if(hum_analog>70)
	{
		u5_printf(" Alarm Alarm hum > 70%%\n");
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,1);
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_7,1);
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_12,1);
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_15,1);
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,0);
	}
	else
	{
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,0);
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_7,0);
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_12,0);
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_15,0);
		HAL_GPIO_WritePin(GPIOC,GPIO_PIN_4,1);
	}
}