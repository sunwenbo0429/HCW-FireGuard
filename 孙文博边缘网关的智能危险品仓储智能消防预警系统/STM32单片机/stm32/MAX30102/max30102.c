#include "max30102.h"


uint8_t r_p,w_p;

// 改进数据缓冲和计算逻辑
// 改进的数据结构定义
typedef struct {
    uint32_t ir_buffer[100];    // 红外数据缓冲区
    uint32_t red_buffer[100];   // 红光数据缓冲区
    int32_t ir_dc_value;        // 红外直流分量
    int32_t red_dc_value;       // 红光直流分量
    int32_t ir_ac_value;        // 红外交流分量
    int32_t red_ac_value;       // 红光交流分量
    int8_t buffer_index;        // 缓冲区索引
    uint8_t heart_rate;         // 心率值
    uint8_t spo2;               // 血氧饱和度值
    bool calculating;           // 是否正在计算
    uint8_t valid_sample_count; // 有效采样计数
    uint8_t prev_peak_detected; // 上一次峰值检测位置
} MAX30102_Data_t;

MAX30102_Data_t max30102_data;

// 初始化数据结构
void MAX30102_Data_Init() {
    for(int i=0; i<100; i++) {
        max30102_data.ir_buffer[i] = 0;
        max30102_data.red_buffer[i] = 0;
    }
    max30102_data.ir_dc_value = 0;
    max30102_data.red_dc_value = 0;
    max30102_data.ir_ac_value = 0;
    max30102_data.red_ac_value = 0;
    max30102_data.buffer_index = 0;
    max30102_data.heart_rate = 0;
    max30102_data.spo2 = 0;
    max30102_data.calculating = false;
    max30102_data.valid_sample_count = 0;
    max30102_data.prev_peak_detected = 0;
}

void MAX30102_Init()
{
    uint8_t buf[2] = {0};
    uint8_t reg_addr;
        
        // 复位    
        buf[0]=0x09;
        buf[1]=0x40;
        HAL_I2C_Master_Transmit(&hi2c1,MAX30102_ADDRESS_W,buf,2,100);
        
        HAL_Delay(10);
        // 设置为心率和血氧模式
        buf[1]=0x03;
        HAL_I2C_Master_Transmit(&hi2c1,MAX30102_ADDRESS_W,buf,2,100);
        // 设置ADC范围和采样率
        buf[0]=0x0A;
        buf[1]=0x2A;
        HAL_I2C_Master_Transmit(&hi2c1,MAX30102_ADDRESS_W,buf,2,100);
        
        // 设置LED电流
        // 1.红色LED电流
        buf[0]=0x0C;
        buf[1]=0x1F;
        HAL_I2C_Master_Transmit(&hi2c1,MAX30102_ADDRESS_W,buf,2,100);
        // 2.红外LED电流
        buf[0]=0x0D;
        buf[1]=0x1F;
        HAL_I2C_Master_Transmit(&hi2c1,MAX30102_ADDRESS_W,buf,2,100);
        // 设置FIFO配置
        buf[0]=0x08;
        buf[1]=0x4F;
        HAL_I2C_Master_Transmit(&hi2c1,MAX30102_ADDRESS_W,buf,2,100);
        
        // 中断配置
        buf[0] = 0x02;
    buf[1] = 0x40;  // 只使能PPG_RDY_EN (新数据就绪)
    HAL_I2C_Master_Transmit(&hi2c1, MAX30102_ADDRESS_W, buf, 2, 100);
    
    // 温度传感器中断可以关闭（如果不使用温度）
    buf[0] = 0x03;
    buf[1] = 0x00;  // 禁用温度中断
    HAL_I2C_Master_Transmit(&hi2c1, MAX30102_ADDRESS_W, buf, 2, 100);
    
    HAL_Delay(50);
}

uint32_t checkmode()
{
    uint8_t spo2=0,register_t;
    // 确认SpO2模式配置
    HAL_I2C_Mem_Read(&hi2c1, MAX30102_ADDRESS_R, 0x09, 
                I2C_MEMADD_SIZE_8BIT, &spo2, 1, 100);

    if((spo2 & 0x07)!=0x03)
    {
        return -1;
    }

    return 0;
    
    
}
uint8_t MAX30102_Get_Data_Count(uint8_t* data_count)
{
    // 读取读写指针值，计算缓冲数据块数量
    HAL_I2C_Mem_Read(&hi2c1, MAX30102_ADDRESS_R, 0x04, 
                             I2C_MEMADD_SIZE_8BIT, &w_p, 1, 100);
    HAL_I2C_Mem_Read(&hi2c1, MAX30102_ADDRESS_R, 0x06, 
                             I2C_MEMADD_SIZE_8BIT, &r_p, 1, 100);
    
    *data_count=(w_p-r_p)&0x1F;
    
    return 0;
}

// 移动平均滤波函数
uint32_t moving_average_filter(uint32_t new_value, uint32_t* buffer, int8_t* index, int window_size) {
    buffer[*index] = new_value;
    *index = (*index + 1) % window_size;
    
    uint64_t sum = 0;
    for(int i=0; i<window_size; i++) {
        sum += buffer[i];
    }
    return sum / window_size;
}

// 优化的数据更新函数
bool MAX30102_Update_Data(uint32_t ir_value, uint32_t red_value) {
    static uint32_t ir_filter_buffer[10];
    static uint32_t red_filter_buffer[10];
    static int8_t ir_filter_index = 0;
    static int8_t red_filter_index = 0;
    
    // 对原始数据进行移动平均滤波
    uint32_t filtered_ir = moving_average_filter(ir_value, ir_filter_buffer, &ir_filter_index, 10);
    uint32_t filtered_red = moving_average_filter(red_value, red_filter_buffer, &red_filter_index, 10);
    
    // 存储滤波后的数据
    max30102_data.ir_buffer[max30102_data.buffer_index] = filtered_ir;
    max30102_data.red_buffer[max30102_data.buffer_index] = filtered_red;
    max30102_data.buffer_index = (max30102_data.buffer_index + 1) % 100;
    
    // 累加有效采样计数
    max30102_data.valid_sample_count++;
    
    // 每采集30个数据点就尝试计算一次（但实际上等缓冲满了）
    if(max30102_data.valid_sample_count >= 30) {
        max30102_data.calculating = true;
        
        // 计算直流分量（平均值）
        uint64_t ir_sum = 0, red_sum = 0;
        int valid_samples = 0;
        for(int i=0; i<100; i++) {
            if(max30102_data.ir_buffer[i] > 0) {
                ir_sum += max30102_data.ir_buffer[i];
                red_sum += max30102_data.red_buffer[i];
                valid_samples++;
            }
        }
        
        if(valid_samples > 0) {
            max30102_data.ir_dc_value = ir_sum / valid_samples;
            max30102_data.red_dc_value = red_sum / valid_samples;
            
            // 寻找峰值并计算交流分量
            int32_t ir_max = 0, ir_min = 0x7FFFFFFF;
            int32_t red_max = 0, red_min = 0x7FFFFFFF;
            for(int i=0; i<100; i++) {
                if(max30102_data.ir_buffer[i] > 0) {
                    if(max30102_data.ir_buffer[i] > ir_max) ir_max = max30102_data.ir_buffer[i];
                    if(max30102_data.ir_buffer[i] < ir_min) ir_min = max30102_data.ir_buffer[i];
                    if(max30102_data.red_buffer[i] > red_max) red_max = max30102_data.red_buffer[i];
                    if(max30102_data.red_buffer[i] < red_min) red_min = max30102_data.red_buffer[i];
                }
            }
            max30102_data.ir_ac_value = (ir_max - ir_min) / 2;
            max30102_data.red_ac_value = (red_max - red_min) / 2;
            
            // 改进的血氧计算算法
            if(max30102_data.ir_dc_value > 50 && max30102_data.red_dc_value > 50) {
                // 计算AC/DC比值
                float ir_ratio = (float)max30102_data.ir_ac_value / max30102_data.ir_dc_value;
                float red_ratio = (float)max30102_data.red_ac_value / max30102_data.red_dc_value;
                
                // 血氧饱和度计算（更准确的经验公式）
                float ratio = red_ratio / ir_ratio;
                if(ratio > 0.02 && ratio < 1.8) {
                    max30102_data.spo2 = 104 - 17 * ratio;
                    if(max30102_data.spo2 < 70) max30102_data.spo2 = 70;
                    if(max30102_data.spo2 > 100) max30102_data.spo2 = 100;
                }
                
                // 改进的峰值检测算法
                int peak_count = 0;
                // 动态阈值计算
                int threshold = max30102_data.ir_dc_value + max30102_data.ir_ac_value / 3; // 调整阈值
                
                // 更严格的峰值检测
                for(int i=3; i<97; i++) {
                    if(max30102_data.ir_buffer[i] > threshold &&
                       max30102_data.ir_buffer[i] > max30102_data.ir_buffer[i-1] &&
                       max30102_data.ir_buffer[i] > max30102_data.ir_buffer[i+1] &&
                       max30102_data.ir_buffer[i] > max30102_data.ir_buffer[i-2] &&
                       max30102_data.ir_buffer[i] > max30102_data.ir_buffer[i+2] &&
                       max30102_data.ir_buffer[i] > max30102_data.ir_buffer[i-3] &&
                       max30102_data.ir_buffer[i] > max30102_data.ir_buffer[i+3]) {
                        
                        // 连续的峰值间隔要求
                        if(i - max30102_data.prev_peak_detected > 15) {
                            peak_count++;
                            max30102_data.prev_peak_detected = i;
                        }
                    }
                }
                
                // 根据峰值计算心率（基于实际采样时间计算）
                if(peak_count > 0) {
                    // 假设每30个数据点约需要2秒（15Hz采样率）
                    float sampling_time = (float)max30102_data.valid_sample_count / 15.0; // 秒
                    max30102_data.heart_rate = (uint8_t)((float)peak_count * 60.0 / sampling_time);
                    
                    if(max30102_data.heart_rate < 50) max30102_data.heart_rate = 50;
                    if(max30102_data.heart_rate > 160) max30102_data.heart_rate = 160;
                }
            }
        }
        
        // 清零有效采样计数
        max30102_data.valid_sample_count = 0;
        max30102_data.calculating = false;
        return true;    // 返回新的计算结果
    }
    return false;       // 还未完成计算
}

void MAX30102_Get_Results(uint8_t *heart_rate, uint8_t *spo2) {
    *heart_rate = max30102_data.heart_rate;
    *spo2 = max30102_data.spo2;
}

uint8_t MAX30102_Read_Data(uint32_t *ir_adc, uint32_t *red_adc)
{
    uint8_t data[6]={0};
    uint8_t data_count;
    uint8_t register_t;
    
    // 强制读取数据（无需判断数据计数器）
    // 直接读取FIFO数据
    HAL_I2C_Mem_Read(
        &hi2c1,          // I2C句柄
        MAX30102_ADDRESS_R,     // 从机地址
        0x07,    // 目标寄存器地址0x07
        I2C_MEMADD_SIZE_8BIT,  // 寄存器地址长度(8位)
        data,              // 接收缓冲区
        6,                     // 读取字节数量(1组SpO2数据=6字节)
        100                    // 超时时间(100ms)
    );
    
    // 封装为18位ADC值
    *ir_adc = ((uint32_t)data[0] << 16) | ((uint32_t)data[1] << 8) | data[2];
    *red_adc = ((uint32_t)data[3] << 16) | ((uint32_t)data[4] << 8) | data[5];
    
    // 更新读指针
    r_p = (r_p + 1) & 0x1F;  // 指针循环累加
    HAL_I2C_Mem_Write(&hi2c1, MAX30102_ADDRESS_W, 0x06, 
                     I2C_MEMADD_SIZE_8BIT, &r_p, 1, 100);
    
    return 0;  // 读取成功
}