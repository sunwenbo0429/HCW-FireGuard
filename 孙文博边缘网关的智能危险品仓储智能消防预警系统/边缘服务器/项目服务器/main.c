#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <wait.h>
#include <signal.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <semaphore.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/un.h>
#include <sys/epoll.h>
#include <dirent.h>

//#include "pack.h"
//#include "dbhelper.h"
#include "mqtt.h"
#include "parse_config.h"
#include "MQTTClient.h"
#include "cJSON.h"

#define TEST "test1"
#define TEST1 "test2"
#define LINUX "linux"
#define SUB_TOPIC "home/+/data"
#define PUB_TOPIC "home/control/command"
#define SENSOR_TOPIC "home/sensor/data" //温湿度数据主题
#define ALARM_TOPIC "home/alarm/smoke"  //烟雾报警主题
#define GAS_LEAK_TOPIC "home/alarm/gas_leak"  //气体泄漏报警主题
#define TEMP_ALARM_TOPIC "home/alarm/temperature"  //温度报警主题
#define HUM_ALARM_TOPIC "home/alarm/humidity"  //湿度报警主题
#define GENERAL_ALARM_TOPIC "home/alarm/general"  //通用报警主题（解除警报等）
#define COMMAND_TOPIC "home/sensor/command" //云端控制命令主题

extern char data[1024];
extern int flags;

typedef struct{
    int fd;
    char client_ip[16];
    int port;
}client_info;

client_info clients[100]; // 最多支持100个客户端连接
int client_count = 0;

int find_client_index(int fd) {
    for (int i = 0; i < client_count; ++i) {
        if (clients[i].fd == fd) {
            return i;
        }
    }
    return -1; // 未找到
}

void add_client(int fd, const char* ip, int port) {
    if (client_count < 100) {
        clients[client_count].fd = fd;
        strncpy(clients[client_count].client_ip, ip, 15);
        clients[client_count].client_ip[15] = '\0'; // 确保字符串结尾
        clients[client_count].port = port;
        client_count++;
        printf("添加新客户端: %s:%d (fd=%d)\n", ip, port, fd);
    } else {
        printf("客户端数量已达上限，无法添加新客户端\n");
    }
}

void remove_client(int fd) {
    int index = find_client_index(fd);
    if (index != -1) {
        printf("移除客户端: %s:%d (fd=%d)\n", clients[index].client_ip, clients[index].port, fd);
        for (int i = index; i < client_count - 1; ++i) {
            clients[i] = clients[i + 1];
        }
        client_count--;
    } else {
        printf("未找到要移除的客户端 (fd=%d)\n", fd);
    }
}

void process_sensor_data(int fd, char * data) {
    printf("接收到单片机数据：%s\n",data);
    
    // 复制数据以便分割处理（strtok会修改原字符串）
    char data_copy[1024];
    strncpy(data_copy, data, sizeof(data_copy) - 1);
    data_copy[sizeof(data_copy) - 1] = '\0';
    
    // 使用循环逐行解析数据
    char *line = data_copy;
    char *next_line = NULL;
    
    while(line != NULL && *line != '\0') {
        // 查找下一个换行符
        next_line = strchr(line, '\n');
        if(next_line != NULL) {
            *next_line = '\0';  // 终止当前行
            next_line++;        // 指向下一行
        }
        
        // 去除行尾的回车符和空格
        int len = strlen(line);
        while(len > 0 && (line[len-1] == '\r' || line[len-1] == ' ' || line[len-1] == '\t')) {
            line[len-1] = '\0';
            len--;
        }
        
        // 跳过空行
        if(len == 0) {
            line = next_line;
            continue;
        }
        
        printf("正在解析行: [%s]\n", line);
        
        // 检查是否为温湿度数据格式：TEM=xx.xx，HUM=xx.xx
        char *tem_ptr = strstr(line, "TEM=");
        char *hum_ptr = strstr(line, "HUM=");
        
        // 检查是否为烟雾传感器数据格式：MQ2:SMOKE 或 MQ2:CLEAN
        char *mq2_ptr = strstr(line, "MQ2:");
        
        int line_parsed = 0; // 标记当前行是否解析成功
        
        // 解析温湿度数据
        if(tem_ptr != NULL && hum_ptr != NULL) {
            float temperature = 0.0f;
            float humidity = 0.0f;
            
            // 打印原始字符串，帮助调试
            printf("  [调试] 温度原始数据: %s\n", tem_ptr);
            printf("  [调试] 湿度原始数据: %s\n", hum_ptr);
            
            sscanf(tem_ptr, "TEM=%f", &temperature);
            sscanf(hum_ptr, "HUM=%f", &humidity);
            
            printf("解析得到 - 温度: %.2f°C, 湿度: %.2f%%\n", temperature, humidity);
            
            // 手动构建JSON字符串，确保两位小数格式
            char json_str[128];
            sprintf(json_str, "{\"temp\":%.2f,\"hum\":%.2f}", temperature, humidity);
            
            // 发布到MQTT主题
            if(mqtt_publish(SENSOR_TOPIC, json_str) == 0) {
                printf("传感器数据已发布到云端 [%s]: %s\n", SENSOR_TOPIC, json_str);
            } else {
                printf("数据发布失败\n");
            }
            line_parsed = 1;
        }
        
        // 解析烟雾传感器数据
        if(mq2_ptr != NULL) {
            char json_str[128];
            
            if(strstr(line, "MQ2:SMOKE") != NULL || strstr(line, "SMOKE DETECTED") != NULL) {
                // 检测到烟雾
                sprintf(json_str, "{\"smoke\":\"detected\"}");
                printf("解析得到 - 烟雾传感器: 检测到烟雾！\n");
            } else if(strstr(line, "MQ2:CLEAN") != NULL) {
                // 空气清洁
                sprintf(json_str, "{\"smoke\":\"clean\"}");
                printf("解析得到 - 烟雾传感器: 空气清洁\n");
            } else {
                // 未知的MQ2状态
                sprintf(json_str, "{\"smoke\":\"unknown\"}");
                printf("解析得到 - 烟雾传感器: 未知状态\n");
            }
            
            // 发布到MQTT烟雾报警主题
            if(mqtt_publish(ALARM_TOPIC, json_str) == 0) {
                printf("烟雾报警数据已发布到云端 [%s]: %s\n", ALARM_TOPIC, json_str);
            } else {
                printf("数据发布失败\n");
            }
            line_parsed = 1;
        }
        
        // 解析气体泄漏报警数据
        // 格式: "Alarm Alarm Get leak" 或包含 "leak" 关键字
        char *leak_ptr = strstr(line, "Alarm Alarm Get leak");
        if(leak_ptr == NULL) {
            leak_ptr = strstr(line, "Get leak");
        }
        if(leak_ptr == NULL) {
            leak_ptr = strstr(line, "leak");
        }
        
        if(leak_ptr != NULL) {
            // 构建气体泄漏报警JSON消息（只发送一个键值对）
            char json_str[64];
            sprintf(json_str, "{\"gas_leak\":\"detected\"}");
            
            printf("[GAS_LEAK_ALARM] Gas leak detected!\n");
            printf("  Raw data: %s\n", line);
            
            // 发布到MQTT气体泄漏报警主题
            if(mqtt_publish(GAS_LEAK_TOPIC, json_str) == 0) {
                printf("  >> Published to cloud [%s]: %s\n", GAS_LEAK_TOPIC, json_str);
            } else {
                printf("  >> ERROR: Failed to publish gas leak alarm!\n");
            }
            
            line_parsed = 1;
        }
        
        // 解析温度过高报警
        // 格式: "Alarm Alarm tem > 45°C" 或类似格式
        char *temp_alarm_ptr = strstr(line, "Alarm Alarm tem");
        if(temp_alarm_ptr == NULL) {
            temp_alarm_ptr = strstr(line, "tem >");
        }
        
        if(temp_alarm_ptr != NULL) {
            char json_str[256];
            time_t now = time(NULL);
            struct tm *timeinfo = localtime(&now);
            char timestamp[64];
            strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);
            
            // 尝试提取温度值
            float temp_value = 0.0f;
            char *temp_num = strstr(line, ">");
            if(temp_num != NULL) {
                sscanf(temp_num, "> %f", &temp_value);
            }
            
            // 构建温度报警JSON消息
            if(temp_value > 0) {
                sprintf(json_str, "{\"alert\":\"temperature_high\",\"status\":\"detected\",\"level\":\"critical\",\"temperature\":%.1f,\"threshold\":45.0,\"timestamp\":\"%s\",\"message\":\"危化品仓库温度过高警报！\"}", 
                       temp_value, timestamp);
            } else {
                sprintf(json_str, "{\"alert\":\"temperature_high\",\"status\":\"detected\",\"level\":\"critical\",\"timestamp\":\"%s\",\"message\":\"危化品仓库温度过高警报！\"}", 
                       timestamp);
            }
            
            printf("[温度报警] 检测到温度过高！\n");
            printf("    原始数据: %s\n", line);
            if(temp_value > 0) {
                printf("    当前温度: %.1f°C (超过阈值 45°C)\n", temp_value);
            }
            printf("    报警时间: %s\n", timestamp);
            
            // 发布到MQTT温度报警主题
            if(mqtt_publish(TEMP_ALARM_TOPIC, json_str) == 0) {
                printf("✓ 温度报警已成功发布到云端 [%s]\n", TEMP_ALARM_TOPIC);
                printf("    消息内容: %s\n", json_str);
            } else {
                printf("✗ 温度报警发布失败！\n");
            }
            
            line_parsed = 1;
        }
        
        // 解析湿度过高报警
        // 格式: "Alarm Alarm hum > 70%" 或类似格式
        char *hum_alarm_ptr = strstr(line, "Alarm Alarm hum");
        if(hum_alarm_ptr == NULL) {
            hum_alarm_ptr = strstr(line, "hum >");
        }
        
        if(hum_alarm_ptr != NULL) {
            char json_str[256];
            time_t now = time(NULL);
            struct tm *timeinfo = localtime(&now);
            char timestamp[64];
            strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);
            
            // 尝试提取湿度值
            float hum_value = 0.0f;
            char *hum_num = strstr(line, ">");
            if(hum_num != NULL) {
                sscanf(hum_num, "> %f", &hum_value);
            }
            
            // 构建湿度报警JSON消息
            if(hum_value > 0) {
                sprintf(json_str, "{\"alert\":\"humidity_high\",\"status\":\"detected\",\"level\":\"warning\",\"humidity\":%.1f,\"threshold\":70.0,\"timestamp\":\"%s\",\"message\":\"危化品仓库湿度过高警报！\"}", 
                       hum_value, timestamp);
            } else {
                sprintf(json_str, "{\"alert\":\"humidity_high\",\"status\":\"detected\",\"level\":\"warning\",\"timestamp\":\"%s\",\"message\":\"危化品仓库湿度过高警报！\"}", 
                       timestamp);
            }
            
            printf("💧 [湿度报警] 检测到湿度过高！\n");
            printf("    原始数据: %s\n", line);
            if(hum_value > 0) {
                printf("    当前湿度: %.1f%% (超过阈值 70%%)\n", hum_value);
            }
            printf("    报警时间: %s\n", timestamp);
            
            // 发布到MQTT湿度报警主题
            if(mqtt_publish(HUM_ALARM_TOPIC, json_str) == 0) {
                printf("✓ 湿度报警已成功发布到云端 [%s]\n", HUM_ALARM_TOPIC);
                printf("    消息内容: %s\n", json_str);
            } else {
                printf("✗ 湿度报警发布失败！\n");
            }
            
            line_parsed = 1;
        }
        
        // 解析解除警报指令
        // 格式: "Lift the alarm"
        char *lift_alarm_ptr = strstr(line, "Lift the alarm");
        if(lift_alarm_ptr == NULL) {
            lift_alarm_ptr = strstr(line, "lift alarm");
        }
        if(lift_alarm_ptr == NULL) {
            lift_alarm_ptr = strstr(line, "LIFT");
        }
        
        if(lift_alarm_ptr != NULL) {
            char json_str[256];
            time_t now = time(NULL);
            struct tm *timeinfo = localtime(&now);
            char timestamp[64];
            strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", timeinfo);
            
            // 构建解除警报JSON消息
            sprintf(json_str, "{\"alert\":\"lift_alarm\",\"status\":\"cleared\",\"level\":\"info\",\"timestamp\":\"%s\",\"message\":\"所有警报已解除\"}", 
                   timestamp);
            
            printf("✅ [解除警报] 收到解除警报指令\n");
            printf("    原始数据: %s\n", line);
            printf("    解除时间: %s\n", timestamp);
            
            // 发布到MQTT通用报警主题
            if(mqtt_publish(GENERAL_ALARM_TOPIC, json_str) == 0) {
                printf("✓ 解除警报消息已成功发布到云端 [%s]\n", GENERAL_ALARM_TOPIC);
                printf("    消息内容: %s\n", json_str);
            } else {
                printf("✗ 解除警报消息发布失败！\n");
            }
            
            line_parsed = 1;
        }
        
        // 解析空气质量数据（TVOC、CH2O、CO2）
        // 格式: TVOC:0.22,CO2:582,CH2O:0.07
        char *tvoc_ptr = strstr(line, "TVOC:");
        char *co2_ptr = strstr(line, "CO2:");
        char *ch2o_ptr = strstr(line, "CH2O:");
        
        if(tvoc_ptr != NULL && co2_ptr != NULL && ch2o_ptr != NULL) {
            float tvoc = 0.0f;
            int co2 = 0;
            float ch2o = 0.0f;
            
            // 打印原始字符串，帮助调试
            printf("  [调试] TVOC原始数据: %s\n", tvoc_ptr);
            printf("  [调试] CO2原始数据: %s\n", co2_ptr);
            printf("  [调试] CH2O原始数据: %s\n", ch2o_ptr);
            
            sscanf(tvoc_ptr, "TVOC:%f", &tvoc);
            sscanf(co2_ptr, "CO2:%d", &co2);
            sscanf(ch2o_ptr, "CH2O:%f", &ch2o);
            
            printf("✓ 解析得到空气质量数据 - TVOC: %.3f mg/m³, CO2: %d ppm, 甲醛(CH2O): %.3f mg/m³\n", 
                   tvoc, co2, ch2o);
            
            // 构建JSON字符串发送到云端
            char json_str[256];
            sprintf(json_str, "{\"TVOC\":%.3f,\"CO2\":%d,\"CH2O\":%.3f}", 
                   tvoc*50, co2, ch2o);
            
            // 发布到MQTT传感器数据主题
            if(mqtt_publish(SENSOR_TOPIC, json_str) == 0) {
                printf("✓ 空气质量数据已成功发布到云端 [%s]: %s\n", SENSOR_TOPIC, json_str);
            } else {
                printf("✗ 空气质量数据发布失败\n");
            }
            
            line_parsed = 1;
        }
        
        // 如果当前行没有解析到任何已知格式，按原始数据处理
        if(!line_parsed && len > 0) {
            // 跳过调试信息行（包含特定关键字的行）
            if(strstr(line, "[MQ2-DO]") == NULL && 
               strstr(line, "***") == NULL &&
               strstr(line, "Pipe") == NULL) {
                cJSON *json_data = cJSON_CreateObject();
                cJSON_AddStringToObject(json_data, "data", line);
                char *json_str = cJSON_PrintUnformatted(json_data);
                
                if(json_str) {
                    if(mqtt_publish(TEST, json_str) == 0) {
                        printf("原始数据已发布到云端 [%s]: %s\n", TEST, json_str);
                    } else {
                        printf("数据发布失败\n");
                    }
                    free(json_str);
                }
                cJSON_Delete(json_data);
            } else {
                printf("跳过调试信息行\n");
            }
        }
        
        // 移动到下一行
        line = next_line;
    }
}

// 辅助函数：获取布尔值（支持JSON布尔、字符串、数字格式）
int get_bool_value(cJSON *item){
    // 判断是否为JSON布尔类型（true或false）
    if(item->type == cJSON_True){
        return 1;
    }
    else if(item->type == cJSON_False){
        return 0;
    }
    // 判断是否为字符串类型的"true"和"false"
    else if(item->type == cJSON_String && item->valuestring != NULL){
        if(strcmp(item->valuestring, "true") == 0){
            return 1;
        }
        else if(strcmp(item->valuestring, "false") == 0){
            return 0;
        }
    }
    // 判断是否为数字类型（非0为true，0为false）
    else if(item->type == cJSON_Number){
        return item->valueint ? 1 : 0;
    }
    return -1; // 无效值
}

// MQTT重连成功后的回调函数，用于重新订阅主题
void on_mqtt_reconnected() {
    printf("[MQTT] 开始重新订阅所有主题...\n");
    
    if(mqtt_subscribe(SUB_TOPIC) == 0) {
        printf("[MQTT] 已重新订阅: %s\n", SUB_TOPIC);
    } else {
        printf("[MQTT] 重新订阅失败: %s\n", SUB_TOPIC);
    }
    
    if(mqtt_subscribe(PUB_TOPIC) == 0) {
        printf("[MQTT] 已重新订阅: %s\n", PUB_TOPIC);
    } else {
        printf("[MQTT] 重新订阅失败: %s\n", PUB_TOPIC);
    }
    
    if(mqtt_subscribe(TEST) == 0) {
        printf("[MQTT] 已重新订阅: %s\n", TEST);
    } else {
        printf("[MQTT] 重新订阅失败: %s\n", TEST);
    }
    
    if(mqtt_subscribe(COMMAND_TOPIC) == 0) {
        printf("[MQTT] 已重新订阅: %s\n", COMMAND_TOPIC);
    } else {
        printf("[MQTT] 重新订阅失败: %s\n", COMMAND_TOPIC);
    }
    
    printf("[MQTT] 所有主题重新订阅完成!\n");
}

void process_cloud_command(){
    if(flags==1){
        printf("接收到云端命令: %s\n",data);
        
        // 解析JSON数据
        cJSON *json = cJSON_Parse(data);
        if(json == NULL){
            printf("JSON解析失败: %s\n", cJSON_GetErrorPtr());
            flags = 0;
            return;
        }
        
        // 检查是否为传感器数据（包含temp和hum字段），如果是则跳过处理
        cJSON *temp_item = cJSON_GetObjectItem(json, "temp");
        cJSON *hum_item = cJSON_GetObjectItem(json, "hum");
        if(temp_item != NULL && hum_item != NULL){
            printf("这是传感器数据，跳过控制命令处理\n");
            cJSON_Delete(json);
            flags = 0;
            return;
        }
        
        // 检查是否为烟雾报警数据（包含smoke字段），如果是则跳过处理
        cJSON *smoke_item = cJSON_GetObjectItem(json, "smoke");
        if(smoke_item != NULL){
            printf("这是烟雾报警数据，跳过控制命令处理\n");
            cJSON_Delete(json);
            flags = 0;
            return;
        }
        
        // 检查是否为空气质量数据（包含TVOC、CH2O、CO2字段），如果是则跳过处理
        cJSON *tvoc_item = cJSON_GetObjectItem(json, "TVOC");
        cJSON *ch2o_item = cJSON_GetObjectItem(json, "CH2O");
        cJSON *co2_item = cJSON_GetObjectItem(json, "CO2");
        if(tvoc_item != NULL || ch2o_item != NULL || co2_item != NULL){
            printf("这是空气质量数据，跳过控制命令处理\n");
            cJSON_Delete(json);
            flags = 0;
            return;
        }
        
        // 检查是否为报警数据（包含alert字段），如果是则跳过处理
        // 支持的报警类型：gas_leak（气体泄漏）、temperature_high（温度过高）、
        //               humidity_high（湿度过高）、lift_alarm（解除警报）
        cJSON *alert_item = cJSON_GetObjectItem(json, "alert");
        if(alert_item != NULL && alert_item->type == cJSON_String){
            if(strcmp(alert_item->valuestring, "gas_leak") == 0){
                printf("这是气体泄漏报警数据，跳过控制命令处理\n");
                cJSON_Delete(json);
                flags = 0;
                return;
            }
            else if(strcmp(alert_item->valuestring, "temperature_high") == 0){
                printf("这是温度过高报警数据，跳过控制命令处理\n");
                cJSON_Delete(json);
                flags = 0;
                return;
            }
            else if(strcmp(alert_item->valuestring, "humidity_high") == 0){
                printf("这是湿度过高报警数据，跳过控制命令处理\n");
                cJSON_Delete(json);
                flags = 0;
                return;
            }
            else if(strcmp(alert_item->valuestring, "lift_alarm") == 0){
                printf("这是解除警报消息，跳过控制命令处理\n");
                cJSON_Delete(json);
                flags = 0;
                return;
            }
        }
        
        // 遍历JSON对象的所有键值对
        cJSON *item = json->child;
        while(item != NULL){
            char command[128] = {0};
            int bool_value = get_bool_value(item);
            
            // ========== 一级响应 ==========
            if(strcmp(item->string, "open_alarm_light") == 0){
                // 打开警报灯开关
                if(bool_value == 1){
                    sprintf(command, "a\n");
                    printf("一级响应：打开警报灯\n");
                }
                else if(bool_value == 0){
                    sprintf(command, "ALARM_LIGHT:OFF\n");
                    printf("一级响应：关闭警报灯\n");
                }
            }
            else if(strcmp(item->string, "upload_alarm") == 0){
                // 上传警报信息到服务器
                if(bool_value == 1){
                    sprintf(command, "UPLOAD_ALARM:START\n");
                    printf("一级响应：开始上传警报信息\n");
                }
                else if(bool_value == 0){
                    sprintf(command, "UPLOAD_ALARM:STOP\n");
                    printf("一级响应：停止上传警报信息\n");
                }
            }
            
            // ========== 二级响应 ==========
            else if(strcmp(item->string, "close_ventilation") == 0){
                // 关闭通风系统
                if(bool_value == 1){
                    sprintf(command, "VENTILATION:CLOSE\n");
                    printf("二级响应：关闭通风系统\n");
                }
                else if(bool_value == 0){
                    sprintf(command, "VENTILATION:OPEN\n");
                    printf("二级响应：打开通风系统\n");
                }
            }
            else if(strcmp(item->string, "close_pipeline") == 0){
                // 关闭输送管道
                if(bool_value == 1){
                    sprintf(command, "PIPELINE:CLOSE\n");
                    printf("二级响应：关闭输送管道\n");
                }
                else if(bool_value == 0){
                    sprintf(command, "PIPELINE:OPEN\n");
                    printf("二级响应：打开输送管道\n");
                }
            }
            else if(strcmp(item->string, "open_secondary_alarm") == 0){
                // 开启二级警报
                if(bool_value == 1){
                    sprintf(command, "SECONDARY_ALARM:ON\n");
                    printf("二级响应：开启二级警报\n");
                }
                else if(bool_value == 0){
                    sprintf(command, "SECONDARY_ALARM:OFF\n");
                    printf("二级响应：关闭二级警报\n");
                }
            }
            else if(strcmp(item->string, "open_fire_extinguisher") == 0){
                // 启动灭火器
                if(bool_value == 1){
                    sprintf(command, "FIRE_EXTINGUISHER:START\n");
                    printf("二级响应：启动灭火器\n");
                }
                else if(bool_value == 0){
                    sprintf(command, "FIRE_EXTINGUISHER:STOP\n");
                    printf("二级响应：停止灭火器\n");
                }
            }
            
            // ========== 三级响应 ==========
            else if(strcmp(item->string, "open_tertiary_alarm") == 0){
                // 打开三级警报器
                if(bool_value == 1){
                    sprintf(command, "TERTIARY_ALARM:ON\n");
                    printf("三级响应：打开三级警报器\n");
                }
                else if(bool_value == 0){
                    sprintf(command, "TERTIARY_ALARM:OFF\n");
                    printf("三级响应：关闭三级警报器\n");
                }
            }
            else if(strcmp(item->string, "open_tertiary_light") == 0){
                // 打开三级警报灯
                if(bool_value == 1){
                    sprintf(command, "TERTIARY_LIGHT:ON\n");
                    printf("三级响应：打开三级警报灯\n");
                }
                else if(bool_value == 0){
                    sprintf(command, "TERTIARY_LIGHT:OFF\n");
                    printf("三级响应：关闭三级警报灯\n");
                }
            }
            else if(strcmp(item->string, "open_alarm_vibration") == 0){
                // 打开警报振动
                if(bool_value == 1){
                    sprintf(command, "ALARM_VIBRATION:ON\n");
                    printf("三级响应：打开警报振动\n");
                }
                else if(bool_value == 0){
                    sprintf(command, "ALARM_VIBRATION:OFF\n");
                    printf("三级响应：关闭警报振动\n");
                }
            }
            else if(strcmp(item->string, "increase_fire_extinguisher") == 0){
                // 加大灭火器功率
                if(bool_value == 1){
                    sprintf(command, "FIRE_EXTINGUISHER:INCREASE\n");
                    printf("三级响应：加大灭火器功率\n");
                }
                else if(bool_value == 0){
                    sprintf(command, "FIRE_EXTINGUISHER:NORMAL\n");
                    printf("三级响应：灭火器恢复正常功率\n");
                }
            }
            else {
                printf("未知的控制键: %s\n", item->string);
            }
            
            // 如果生成了有效命令，发送给所有单片机
            if(strlen(command) > 0){
                for(int i=0; i<client_count; i++){
                    int fd = clients[i].fd;
                    write(fd, command, strlen(command));
                    printf("已将命令 [%s] 发送给单片机 %s:%d (fd=%d)\n",
                           command, clients[i].client_ip, clients[i].port, fd);
                }
            }
            
            // 移动到下一个键值对
            item = item->next;
        }
        
        // 释放JSON对象
        cJSON_Delete(json);
        flags = 0;
    }
    return;
}

int main(int argc, const char *argv[])
{
    if(argc < 2){
		printf("请输入端口号\n");
		return 1;
	}
    short port = atoi(argv[1]);
	// "abc123" -> 0
	int server = socket(AF_INET,SOCK_STREAM,0);
        // 设置端口复用
    int optval = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

	struct sockaddr_in addr = {0};
	addr.sin_family = AF_INET;	
	addr.sin_port = htons(port);
	addr.sin_addr.s_addr = inet_addr("0.0.0.0");

	if(bind(server,(struct sockaddr*)&addr,sizeof(addr)) == -1){
		perror("bind");
		return 1;
	}

    listen(server,10);

	// 创建epoll监视列表
	int epfd = epoll_create1(EPOLL_CLOEXEC);

	// 将 0 和 server 添加进入监视列表
	struct epoll_event epoll_stdin = {events : EPOLLIN , data:{fd:0}};
	struct epoll_event epoll_server = {events : EPOLLIN , data:{fd : server}};

	epoll_ctl(epfd,EPOLL_CTL_ADD,0,&epoll_stdin);
    epoll_ctl(epfd,EPOLL_CTL_ADD,server,&epoll_server);

    int eplen=2; // 监视的描述符个数

    // 设置MQTT重连成功的回调函数
    mqtt_set_reconnect_callback(on_mqtt_reconnected);
    
    // mqtt_init() 尝试初始连接，失败会在后台继续重连
    int mqtt_connected = (mqtt_init() == 0);
    
    if(mqtt_connected) {
        // MQTT连接成功，订阅主题
        if(mqtt_subscribe(SUB_TOPIC)<0) {
            printf("MQTT %s 订阅主题失败\n",SUB_TOPIC);
        }

        if(mqtt_subscribe(PUB_TOPIC)<0) {
            printf("MQTT %s 订阅主题失败\n",PUB_TOPIC);
        }

        if(mqtt_subscribe(TEST)<0) {
            printf("MQTT %s 订阅主题失败\n",TEST);
        }

        if(mqtt_subscribe(COMMAND_TOPIC)<0) {
            printf("MQTT %s 订阅主题失败\n",COMMAND_TOPIC);
        }
    } else {
        printf("[警告] MQTT初始连接失败，将在后台持续重连\n");
        printf("[提示] 程序将正常运行，MQTT重连成功后需要手动重新订阅主题\n");
    }

    printf("==================================================\n");
    printf("  危化品仓储智能消防预警系统边缘网关\n");
    printf("==================================================\n");
    printf("边缘服务器启动成功!\n");
    printf("监听端口: %d\n", port);
    printf("\n[订阅主题]\n");
    printf("  - %s (接收云端指令)\n", SUB_TOPIC);
    printf("  - %s (接收云端控制命令)\n", COMMAND_TOPIC);
    printf("\n[发布主题]\n");
    printf("  - %s (温湿度传感器数据)\n", SENSOR_TOPIC);
    printf("  - %s (烟雾报警)\n", ALARM_TOPIC);
    printf("  - %s (气体泄漏报警)\n", GAS_LEAK_TOPIC);
    printf("  - %s (温度报警)\n", TEMP_ALARM_TOPIC);
    printf("  - %s (湿度报警)\n", HUM_ALARM_TOPIC);
    printf("  - %s (通用报警/解除警报)\n", GENERAL_ALARM_TOPIC);
    printf("  - %s (其他数据)\n", TEST);
    printf("==================================================\n\n");

    while(1){
		// 提前准备一个激活列表
		struct epoll_event list[20] = {0};
		int count = epoll_wait(epfd,list,eplen,-1);

		for(int i=0;i<count;i++){
			// list里面全都是激活的描述符，最多判断一下 ，以何种方式激活的

			// 将激活的具体描述符单独取出
			int fd = list[i].data.fd;
			if(fd == 0){
				char buf[1024] = "";
				scanf("%s",buf);
				getchar();
				printf("键盘输入数据:%s\n",buf);
                mqtt_publish(LINUX,buf);
                printf("边缘服务器已向云端发送：%s\n",buf);
				continue;
			}

            if(fd == server ){
                printf("有单片机连接\n");
                struct sockaddr_in client_addr = {0};
                socklen_t client_len = sizeof(client_addr);
                int client = accept(fd,(struct sockaddr*)&client_addr,&client_len);
                printf("新连接的单片机的ip = %s\n",inet_ntoa(client_addr.sin_addr));
                printf("新连接的单片机的port = %d\n",ntohs(client_addr.sin_port));
                
                struct epoll_event epoll_client = {events : EPOLLIN , data:{fd : client}};
                if(epoll_ctl(epfd,EPOLL_CTL_ADD,client,&epoll_client)==0) {
                    add_client(client, inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                    eplen++;
                } else {
                    printf("添加单片机客户端到epoll失败\n");
                    close(client);
                }
                
                continue;
            }

			// 剩下的都是客户端描述符
			char arr[512]="";
			if(0==read(fd,arr,511)){
				printf("单片机断开连接\n");
				//移除
				epoll_ctl(epfd,EPOLL_CTL_DEL,fd,NULL);
                remove_client(fd);
                close(fd);
				eplen--;
			}
            else if(strlen(arr)>0){
                arr[strlen(arr)]='\0';
                printf("单片机发来数据:%s\n",arr);
                process_sensor_data(fd,arr);
            }
			process_cloud_command();
		}
	}
	return 0;
}