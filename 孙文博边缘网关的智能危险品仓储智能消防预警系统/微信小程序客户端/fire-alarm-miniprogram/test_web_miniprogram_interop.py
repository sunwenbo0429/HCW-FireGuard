#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
微信小程序与Web系统互操作测试脚本
测试小程序能否正确接收和解析Web系统发送的MQTT消息
"""

import paho.mqtt.client as mqtt
import json
import time
import random

# MQTT配置（与Web系统一致）
MQTT_BROKER = "broker.emqx.io"
MQTT_PORT = 1883
MQTT_TOPIC_SENSOR = "home/sensor/data"
MQTT_TOPIC_CONTROL = "home/control/command"
MQTT_TOPIC_ALARM = "home/alarm/smoke"

def on_connect(client, userdata, flags, rc):
    """连接回调"""
    if rc == 0:
        print("✓ 成功连接到MQTT服务器")
        print(f"  服务器: {MQTT_BROKER}:{MQTT_PORT}")
        print()
    else:
        print(f"✗ 连接失败，错误码: {rc}")

def on_message(client, userdata, msg):
    """消息接收回调"""
    print(f"📨 收到消息 [{msg.topic}]:")
    try:
        data = json.loads(msg.payload.decode())
        print(f"   {json.dumps(data, indent=2, ensure_ascii=False)}")
    except:
        print(f"   {msg.payload.decode()}")
    print()

def generate_web_format_data():
    """生成Web系统格式的传感器数据（temp/hum键名）"""
    return {
        "temp": round(20 + random.random() * 15, 1),  # Web系统使用 temp
        "hum": round(40 + random.random() * 40, 1),   # Web系统使用 hum
        "smoke": random.randint(0, 300),
        "gas": random.randint(0, 200),
        "timestamp": time.strftime("%Y-%m-%d %H:%M:%S")
    }

def generate_miniprogram_format_data():
    """生成小程序格式的传感器数据（temperature/humidity键名）"""
    return {
        "temperature": round(20 + random.random() * 15, 1),  # 小程序使用 temperature
        "humidity": round(40 + random.random() * 40, 1),     # 小程序使用 humidity
        "smoke": random.randint(0, 300),
        "gas": random.randint(0, 200),
        "timestamp": time.strftime("%Y-%m-%d %H:%M:%S"),
        "device_id": "test_miniprogram"
    }

def test_web_to_miniprogram(client):
    """测试1: 发送Web格式数据，小程序应能正确接收"""
    print("=" * 60)
    print("测试 1: Web系统 → 微信小程序")
    print("=" * 60)
    print("发送Web格式的传感器数据（使用 temp/hum 键名）")
    print("小程序应该能够正确接收并显示这些数据\n")
    
    for i in range(3):
        data = generate_web_format_data()
        payload = json.dumps(data)
        
        print(f"📤 发送第 {i+1} 条消息:")
        print(f"   主题: {MQTT_TOPIC_SENSOR}")
        print(f"   数据: {json.dumps(data, ensure_ascii=False)}")
        
        result = client.publish(MQTT_TOPIC_SENSOR, payload, qos=1)
        
        if result.rc == mqtt.MQTT_ERR_SUCCESS:
            print("   ✓ 发送成功\n")
        else:
            print(f"   ✗ 发送失败: {result.rc}\n")
        
        time.sleep(2)

def test_miniprogram_to_web(client):
    """测试2: 发送小程序格式数据，Web系统应能正确接收"""
    print("=" * 60)
    print("测试 2: 微信小程序 → Web系统")
    print("=" * 60)
    print("发送小程序格式的传感器数据（使用 temperature/humidity 键名）")
    print("Web系统应该能够正确接收并显示这些数据\n")
    
    for i in range(3):
        data = generate_miniprogram_format_data()
        payload = json.dumps(data)
        
        print(f"📤 发送第 {i+1} 条消息:")
        print(f"   主题: {MQTT_TOPIC_SENSOR}")
        print(f"   数据: {json.dumps(data, ensure_ascii=False)}")
        
        result = client.publish(MQTT_TOPIC_SENSOR, payload, qos=1)
        
        if result.rc == mqtt.MQTT_ERR_SUCCESS:
            print("   ✓ 发送成功\n")
        else:
            print(f"   ✗ 发送失败: {result.rc}\n")
        
        time.sleep(2)

def test_control_commands(client):
    """测试3: 发送控制命令"""
    print("=" * 60)
    print("测试 3: 控制命令测试")
    print("=" * 60)
    print("发送各种控制命令，测试小程序和Web系统的响应\n")
    
    commands = [
        {"open_alarm_light": True},
        {"upload_alarm": True},
        {"close_ventilation": True},
        {"open_fire_extinguisher": True}
    ]
    
    for i, cmd in enumerate(commands, 1):
        payload = json.dumps(cmd)
        
        print(f"📤 发送第 {i} 条控制命令:")
        print(f"   主题: {MQTT_TOPIC_CONTROL}")
        print(f"   命令: {json.dumps(cmd, ensure_ascii=False)}")
        
        result = client.publish(MQTT_TOPIC_CONTROL, payload, qos=1)
        
        if result.rc == mqtt.MQTT_ERR_SUCCESS:
            print("   ✓ 发送成功\n")
        else:
            print(f"   ✗ 发送失败: {result.rc}\n")
        
        time.sleep(1.5)

def test_alarm(client):
    """测试4: 发送烟雾警报"""
    print("=" * 60)
    print("测试 4: 烟雾警报测试")
    print("=" * 60)
    print("发送烟雾警报，测试系统响应\n")
    
    # 触发警报
    alarm_detected = {
        "smoke": "detected",
        "level": 2,
        "timestamp": time.strftime("%Y-%m-%d %H:%M:%S")
    }
    
    print("📤 发送烟雾警报 (detected):")
    print(f"   主题: {MQTT_TOPIC_ALARM}")
    print(f"   数据: {json.dumps(alarm_detected, ensure_ascii=False)}")
    
    result = client.publish(MQTT_TOPIC_ALARM, json.dumps(alarm_detected), qos=1)
    print("   ✓ 发送成功\n" if result.rc == mqtt.MQTT_ERR_SUCCESS else f"   ✗ 发送失败: {result.rc}\n")
    
    time.sleep(3)
    
    # 解除警报
    alarm_clean = {
        "smoke": "clean",
        "timestamp": time.strftime("%Y-%m-%d %H:%M:%S")
    }
    
    print("📤 发送警报解除 (clean):")
    print(f"   主题: {MQTT_TOPIC_ALARM}")
    print(f"   数据: {json.dumps(alarm_clean, ensure_ascii=False)}")
    
    result = client.publish(MQTT_TOPIC_ALARM, json.dumps(alarm_clean), qos=1)
    print("   ✓ 发送成功\n" if result.rc == mqtt.MQTT_ERR_SUCCESS else f"   ✗ 发送失败: {result.rc}\n")

def test_continuous_monitoring(client, duration=30):
    """测试5: 持续监控模式"""
    print("=" * 60)
    print(f"测试 5: 持续监控模式 ({duration}秒)")
    print("=" * 60)
    print("模拟实时传感器数据流，同时使用Web和小程序格式\n")
    
    start_time = time.time()
    count = 0
    
    while time.time() - start_time < duration:
        count += 1
        
        # 交替发送Web格式和小程序格式
        if count % 2 == 0:
            data = generate_web_format_data()
            format_type = "Web格式"
        else:
            data = generate_miniprogram_format_data()
            format_type = "小程序格式"
        
        payload = json.dumps(data)
        
        print(f"📤 [{count}] 发送 {format_type} 数据:")
        print(f"   {json.dumps(data, ensure_ascii=False)}")
        
        result = client.publish(MQTT_TOPIC_SENSOR, payload, qos=1)
        
        if result.rc == mqtt.MQTT_ERR_SUCCESS:
            print("   ✓ 发送成功\n")
        else:
            print(f"   ✗ 发送失败: {result.rc}\n")
        
        time.sleep(2)

def main():
    """主函数"""
    print("\n" + "=" * 60)
    print("  微信小程序 ⟷ Web系统 互操作性测试")
    print("=" * 60)
    print()
    
    # 创建MQTT客户端
    client = mqtt.Client(client_id="interop_test_" + str(int(time.time())))
    client.on_connect = on_connect
    client.on_message = on_message
    
    print("正在连接MQTT服务器...")
    try:
        client.connect(MQTT_BROKER, MQTT_PORT, 60)
        client.loop_start()
        time.sleep(1)
    except Exception as e:
        print(f"✗ 连接失败: {e}")
        return
    
    # 订阅所有相关主题以监听响应
    topics = [
        MQTT_TOPIC_SENSOR,
        MQTT_TOPIC_CONTROL,
        MQTT_TOPIC_ALARM,
        "home/#"  # 订阅所有home主题
    ]
    
    for topic in topics:
        client.subscribe(topic, qos=1)
    
    print("\n📌 测试说明:")
    print("   1. 请确保微信小程序或Web系统已连接到相同的MQTT服务器")
    print("   2. 观察小程序和Web系统的界面更新")
    print("   3. 验证数据是否正确显示\n")
    
    try:
        # 运行测试
        test_web_to_miniprogram(client)
        time.sleep(2)
        
        test_miniprogram_to_web(client)
        time.sleep(2)
        
        test_control_commands(client)
        time.sleep(2)
        
        test_alarm(client)
        time.sleep(2)
        
        # 询问是否运行持续监控
        print("\n是否运行持续监控测试？(30秒)")
        print("这将持续发送数据，用于测试实时更新功能")
        response = input("输入 'y' 继续，或按回车跳过: ").strip().lower()
        
        if response == 'y':
            test_continuous_monitoring(client, duration=30)
        
        print("\n" + "=" * 60)
        print("  测试完成！")
        print("=" * 60)
        print("\n✓ 所有测试消息已发送")
        print("✓ 请检查小程序和Web系统是否正确显示数据")
        print("\n提示: 按 Ctrl+C 断开连接并退出\n")
        
        # 保持连接以接收响应
        while True:
            time.sleep(1)
            
    except KeyboardInterrupt:
        print("\n\n正在断开连接...")
        client.loop_stop()
        client.disconnect()
        print("✓ 已断开连接\n")

if __name__ == "__main__":
    main()

