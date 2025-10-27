#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
界面模式切换测试脚本

测试温湿度数据在不同界面模式下的显示行为：
- 图形模式：温湿度数据应显示在 textEdit_mqtt_messages
- 数据模式：温湿度数据不应显示在 textEdit_mqtt_messages

使用方法：
1. 先运行Qt程序并连接MQTT
2. 点击"图形"按钮
3. 运行此脚本：python test_mode_switching.py
4. 观察 textEdit_mqtt_messages 应该显示温湿度数据
5. 点击"数据"按钮
6. 脚本会继续发送数据
7. 观察 textEdit_mqtt_messages 应该不再显示温湿度数据
"""

import paho.mqtt.client as mqtt
import json
import time
from datetime import datetime

# MQTT配置
BROKER = "localhost"
PORT = 1883
TOPIC = "home/sensor/data"

def create_sensor_data(temp, hum):
    """创建传感器数据JSON"""
    return {
        "temp": temp,
        "hum": hum
    }

def main():
    print("=" * 60)
    print("界面模式切换测试")
    print("=" * 60)
    print()
    
    # 连接MQTT
    print(f"正在连接到MQTT服务器 {BROKER}:{PORT}...")
    client = mqtt.Client()
    
    try:
        client.connect(BROKER, PORT, 60)
    except Exception as e:
        print(f"❌ 连接失败: {e}")
        print("请确保MQTT服务器正在运行！")
        return
    
    print("✓ 连接成功！")
    print()
    
    # 阶段1：图形模式测试
    print("=" * 60)
    print("阶段1：图形模式测试")
    print("=" * 60)
    print("请确保Qt程序已切换到【图形】模式！")
    print("在接下来的30秒内，请保持在图形模式...")
    print()
    
    input("准备好后按 Enter 开始发送数据...")
    print()
    
    print("📊 开始发送数据（图形模式）...")
    for i in range(5):
        temp = 20.0 + i * 2
        hum = 50.0 + i * 3
        data = create_sensor_data(temp, hum)
        
        timestamp = datetime.now().strftime("%H:%M:%S")
        print(f"[{timestamp}] 发送: 温度={temp}°C, 湿度={hum}%")
        
        client.publish(TOPIC, json.dumps(data))
        time.sleep(3)
    
    print()
    print("✅ 图形模式数据发送完成")
    print()
    print("预期结果：")
    print("  ✓ textEdit_mqtt_messages 应该显示5条温湿度数据")
    print("  ✓ 折线图应该更新")
    print()
    
    # 阶段2：数据模式测试
    print("=" * 60)
    print("阶段2：数据模式测试")
    print("=" * 60)
    print("⚠️  请立即切换到【数据】模式！")
    print("点击Qt程序中的'数据'按钮...")
    print()
    
    input("切换完成后按 Enter 继续...")
    print()
    
    print("📋 开始发送数据（数据模式）...")
    for i in range(5):
        temp = 30.0 + i * 2
        hum = 40.0 + i * 3
        data = create_sensor_data(temp, hum)
        
        timestamp = datetime.now().strftime("%H:%M:%S")
        print(f"[{timestamp}] 发送: 温度={temp}°C, 湿度={hum}%")
        
        client.publish(TOPIC, json.dumps(data))
        time.sleep(3)
    
    print()
    print("✅ 数据模式数据发送完成")
    print()
    print("预期结果：")
    print("  ✓ textEdit_mqtt_messages 应该【不】显示新的温湿度数据")
    print("  ✓ LCD数字显示应该更新")
    print()
    
    # 阶段3：再次切换到图形模式
    print("=" * 60)
    print("阶段3：再次切换回图形模式")
    print("=" * 60)
    print("⚠️  请再次切换到【图形】模式！")
    print()
    
    input("切换完成后按 Enter 继续...")
    print()
    
    print("📊 开始发送数据（图形模式）...")
    for i in range(5):
        temp = 25.0 + i * 1.5
        hum = 55.0 + i * 2
        data = create_sensor_data(temp, hum)
        
        timestamp = datetime.now().strftime("%H:%M:%S")
        print(f"[{timestamp}] 发送: 温度={temp}°C, 湿度={hum}%")
        
        client.publish(TOPIC, json.dumps(data))
        time.sleep(3)
    
    print()
    print("✅ 再次图形模式数据发送完成")
    print()
    print("预期结果：")
    print("  ✓ textEdit_mqtt_messages 应该【又开始】显示温湿度数据")
    print("  ✓ 折线图应该继续更新")
    print()
    
    # 断开连接
    client.disconnect()
    
    # 测试总结
    print("=" * 60)
    print("测试完成！")
    print("=" * 60)
    print()
    print("检查清单：")
    print()
    print("[ ] 阶段1（图形模式）：textEdit_mqtt_messages 显示了温湿度数据")
    print("[ ] 阶段2（数据模式）：textEdit_mqtt_messages 没有显示温湿度数据")
    print("[ ] 阶段3（图形模式）：textEdit_mqtt_messages 又开始显示温湿度数据")
    print("[ ] 应用程序输出显示 '(图形模式)' 或 '(数据模式)' 标识")
    print("[ ] LCD显示在数据模式下正常更新")
    print("[ ] 折线图在图形模式下正常更新")
    print()
    print("如果以上全部符合，说明功能正常工作！✅")
    print()

if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        print("\n\n测试被用户中断")
    except Exception as e:
        print(f"\n❌ 发生错误: {e}")
        import traceback
        traceback.print_exc()

