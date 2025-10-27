#include "main.h"
#include "gpio.h"
#include "i2c.h"
#include "usart.h"
#include "stdio.h"

#define SHT20_ADDR 0x40    // SHT20空气温湿度的设备地址

#define SHT20_ADDR_W ((SHT20_ADDR<<1) | 0x0)    // 写数据寻址信号：7位从机地址+W

#define SHT20_ADDR_R ((SHT20_ADDR<<1) | 0x1)    // 读数据寻址信号：7位从机地址+R

#define TEM_CMD 0xE3        // 温度数字量的寄存器地址/命令码（可在SHT20芯片手册中查看）
#define HUM_CMD 0xE5        // 湿度数字量的寄存器地址/命令码（可在SHT20芯片手册中查看）

/*
 * 功能：用于获取空气温度/湿度的数字量
 * 参数：cmd：命令码/8位寄存器地址
 * 返回值：返回获取的空气的温度/湿度
*/
uint16_t Get_Hum_Tem_Digital(uint8_t cmd);

/*
 * 功能：用于SHT20温湿度数字量->模拟量，并打印输出
 * 参数：num_hum：SHT20采集的湿度的数字量、num_tem：SHT20采集的温度的数字量
 * 返回值：无
*/
void SHT20_tem_printf(uint16_t num_tem);
void SHT20_hum_printf(uint16_t num_hum);