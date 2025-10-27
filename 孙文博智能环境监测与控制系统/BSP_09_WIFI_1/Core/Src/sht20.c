#include "sht20.h"
#include "wifi.h"


/*
 * 功能：用于获取空气温度/湿度的数字量
 * 参数：cmd：命令码/8位寄存器地址
 * 返回值：返回获取的空气的温度/湿度的数字量
*/
uint16_t Get_Hum_Tem_Digital(uint8_t cmd)
{
    // 定义一个数组用于接收数字量
    uint8_t buf[2] = {0x00, 0x00};
    
    // 定义一个用于存放完整数字量的变量
    uint16_t num = 0;
    
    // 主机向IIC总线上发送 从机地址+W 和 8位寄存器地址
    // 作用：找到从机、并告诉从机需要使用的8位寄存器地址
    HAL_I2C_Master_Transmit(&hi2c1, SHT20_ADDR_W, &cmd, 1, 10);
    
    // 延时等待，等待空气温湿度采集、转化、存储到寄存器中
    HAL_Delay(90);
    
    // 主机从IIC总线上读取数据到buf中（SHT20使用的是MSB）
    // 高8位数据存放在buf[0]中、低8位数据存放在buf[1]中
    // 此函数的超时检测需要100ms左右才能完整执行成功
    HAL_I2C_Master_Receive(&hi2c1, SHT20_ADDR_R, buf, 2, 100);
    
    // 将高8位数据和低8位数据拼接到一起
    num = ((buf[0] << 8) | buf[1]);

    return num;
}

/*
 * 功能：用于SHT20温湿度数字量->模拟量，并打印输出
 * 参数：num_hum：SHT20采集的湿度的数字量、num_tem：SHT20采集的温度的数字量
 * 返回值：无
*/
void SHT20_tem_printf(uint16_t num_tem)
{
    // 定义一个用于存放温度模拟量的变量
    float tem = 0;
    // 定义一个用于存放湿度模拟量的变量
    float hum = 0;
    
    // 通过数字量->模拟量公式获取数据
    // 温度
    tem = 175.72 * num_tem / 65536 - 46.85;
    
    // 湿度
    //hum = 125 * num_hum / 65536 - 6;
    
    //u5_printf("tem=%.2f, hum=%.2f\n", tem, hum);
		MQTTsend("TEM","tem",tem);
		//MQTTsend("HUM","hum",hum);
}
void SHT20_hum_printf(uint16_t num_hum)
{
    // 定义一个用于存放温度模拟量的变量
    //float tem = 0;
    // 定义一个用于存放湿度模拟量的变量
    float hum = 0;
    
    // 通过数字量->模拟量公式获取数据
    // 温度
    //tem = 175.72 * num_tem / 65536 - 46.85;
    
    // 湿度
    hum = 125 * num_hum / 65536 - 6;
    
    //u5_printf("tem=%.2f, hum=%.2f\n", tem, hum);
		//MQTTsend("TEM","tem",tem);
		MQTTsend("HUM","hum",hum);
}