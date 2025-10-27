#!/usr/bin/env python3
"""
MQTT温湿度数据发布测试脚本
用于测试Qt应用程序接收和显示温湿度数据

使用方法:
1. 确保已安装 paho-mqtt: pip install paho-mqtt
2. 修改下面的MQTT服务器配置
3. 运行脚本: python test_mqtt_publish.py
"""

import paho.mqtt.client as mqtt
import json
import time
import random

# ============ MQTT配置 ============
MQTT_HOST = "localhost"      # MQTT服务器地址
MQTT_PORT = 1883            # MQTT服务器端口
MQTT_USERNAME = ""          # 用户名（如不需要则留空）
MQTT_PASSWORD = ""          # 密码（如不需要则留空）
MQTT_TOPIC = "home/sensor/data"  # 发布主题

# ============ 数据配置 ============
PUBLISH_INTERVAL = 2        # 发布间隔（秒）
TEMP_MIN = 20.0            # 最低温度
TEMP_MAX = 30.0            # 最高温度
HUM_MIN = 40.0             # 最低湿度
HUM_MAX = 80.0             # 最高湿度

# 模拟温度变化趋势
current_temp = 25.0
current_hum = 60.0
temp_trend = 0.5
hum_trend = 2.0

def on_connect(client, userdata, flags, rc):
    """连接回调"""
    if rc == 0:
        print("✓ 成功连接到MQTT服务器")
        print(f"  服务器: {MQTT_HOST}:{MQTT_PORT}")
        print(f"  主题: {MQTT_TOPIC}")
        print(f"  发布间隔: {PUBLISH_INTERVAL}秒")
        print("-" * 50)
    else:
        print(f"✗ 连接失败，错误码: {rc}")

def on_publish(client, userdata, mid):
    """发布回调"""
    pass

def generate_sensor_data():
    """生成模拟传感器数据（带趋势变化）"""
    global current_temp, current_hum, temp_trend, hum_trend
    
    # 温度变化
    current_temp += random.uniform(-0.5, 0.5) + temp_trend * 0.1
    if current_temp > TEMP_MAX:
        current_temp = TEMP_MAX
        temp_trend = -abs(temp_trend)
    elif current_temp < TEMP_MIN:
        current_temp = TEMP_MIN
        temp_trend = abs(temp_trend)
    
    # 湿度变化
    current_hum += random.uniform(-2, 2) + hum_trend * 0.1
    if current_hum > HUM_MAX:
        current_hum = HUM_MAX
        hum_trend = -abs(hum_trend)
    elif current_hum < HUM_MIN:
        current_hum = HUM_MIN
        hum_trend = abs(hum_trend)
    
    return {
        "temp": round(current_temp, 2),
        "hum": round(current_hum, 2)
    }

def main():
    """主函数"""
    print("=" * 50)
    print("MQTT温湿度数据发布测试工具")
    print("=" * 50)
    
    # 创建MQTT客户端
    client = mqtt.Client(client_id="python_test_publisher")
    client.on_connect = on_connect
    client.on_publish = on_publish
    
    # 设置用户名密码（如果需要）
    if MQTT_USERNAME and MQTT_PASSWORD:
        client.username_pw_set(MQTT_USERNAME, MQTT_PASSWORD)
        print(f"已设置认证: 用户名={MQTT_USERNAME}")
    
    try:
        # 连接服务器
        print(f"正在连接到 {MQTT_HOST}:{MQTT_PORT}...")
        client.connect(MQTT_HOST, MQTT_PORT, 60)
        client.loop_start()
        
        # 等待连接建立
        time.sleep(1)
        
        # 持续发布数据
        counter = 0
        while True:
            counter += 1
            
            # 生成数据
            data = generate_sensor_data()
            
            # 转换为JSON
            json_data = json.dumps(data)
            
            # 发布消息
            result = client.publish(MQTT_TOPIC, json_data, qos=1)
            
            # 显示信息
            timestamp = time.strftime("%H:%M:%S")
            if result.rc == mqtt.MQTT_ERR_SUCCESS:
                print(f"[{timestamp}] #{counter:03d} 📤 发布成功: 温度={data['temp']:5.2f}°C, 湿度={data['hum']:5.2f}%")
            else:
                print(f"[{timestamp}] #{counter:03d} ❌ 发布失败")
            
            # 等待下一次发布
            time.sleep(PUBLISH_INTERVAL)
            
    except KeyboardInterrupt:
        print("\n")
        print("-" * 50)
        print(f"✓ 共发布了 {counter} 条消息")
        print("程序已停止")
    except Exception as e:
        print(f"\n❌ 发生错误: {e}")
    finally:
        client.loop_stop()
        client.disconnect()

if __name__ == "__main__":
    main()

