#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
湿度和烟雾警报测试脚本
测试湿度连续接收判断和烟雾MQTT警报功能
"""

import paho.mqtt.client as mqtt
import json
import time

# MQTT配置
BROKER = "broker.emqx.io"
PORT = 1883
TOPIC_HUMIDITY = "home/alarm/humidity"
TOPIC_SMOKE = "home/alarm/smoke"
TOPIC_SENSOR = "home/sensor/data"

def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print("✅ 已连接到MQTT服务器")
    else:
        print(f"❌ 连接失败，返回码: {rc}")

def send_humidity_alarm(client, level=1, value=85.0):
    """发送湿度警报"""
    data = {
        "message": "湿度异常！",
        "level": level,
        "value": value
    }
    client.publish(TOPIC_HUMIDITY, json.dumps(data))
    print(f"📤 发送湿度警报: level={level}, value={value}%")

def send_smoke_alarm(client, level=3, message="检测到烟雾！"):
    """发送烟雾警报"""
    data = {
        "message": message,
        "level": level
    }
    client.publish(TOPIC_SMOKE, json.dumps(data))
    print(f"📤 发送烟雾警报: level={level}, message={message}")

def send_sensor_data(client, temp=25.0, hum=50.0, tvoc=0.3):
    """发送传感器数据（温度、湿度、TVOC）"""
    data = {
        "temp": temp,
        "hum": hum,
        "TVOC": tvoc
    }
    client.publish(TOPIC_SENSOR, json.dumps(data))
    print(f"📤 发送传感器数据: temp={temp}°C, hum={hum}%, TVOC={tvoc} mg/m³")

def test_humidity_continuous_alarm(client):
    """测试湿度连续接收判断"""
    print("\n" + "=" * 60)
    print("🧪 测试1: 湿度单次警报（不应弹窗、不显示）")
    print("=" * 60)
    send_humidity_alarm(client, level=2, value=85.0)
    print("⏳ 等待3秒...\n")
    time.sleep(3)
    
    print("=" * 60)
    print("🧪 测试2: 湿度连续警报（5秒内第2次，应弹窗并显示一次）")
    print("=" * 60)
    send_humidity_alarm(client, level=2, value=86.0)
    print("⏳ 等待2秒...")
    time.sleep(2)
    send_humidity_alarm(client, level=2, value=87.0)  # 第2次
    print("⏳ 等待2秒...")
    time.sleep(2)
    send_humidity_alarm(client, level=2, value=88.0)  # 第3次，不应再显示
    print("⏳ 等待3秒...\n")
    time.sleep(3)
    
    print("=" * 60)
    print("🧪 测试3: 超时后重新发送（应重新开始判断）")
    print("=" * 60)
    print("⏳ 等待6秒（超过5秒窗口）...")
    time.sleep(6)
    send_humidity_alarm(client, level=2, value=89.0)  # 超时后第1次，不应弹窗
    print("⏳ 等待2秒...")
    time.sleep(2)
    send_humidity_alarm(client, level=2, value=90.0)  # 超时后第2次，应弹窗
    print("⏳ 等待3秒...\n")
    time.sleep(3)

def test_smoke_mqtt_alarm(client):
    """测试烟雾MQTT警报"""
    print("\n" + "=" * 60)
    print("🧪 测试4: 发送烟雾警报MQTT消息（应弹窗并显示）")
    print("=" * 60)
    print("📌 预期：弹出烟雾警报对话框，并在listWidget_c21中显示")
    send_smoke_alarm(client, level=3, message="检测到烟雾！当前TVOC浓度: 0.8 mg/m³")
    print("⏳ 等待3秒...\n")
    time.sleep(3)
    
    print("=" * 60)
    print("🧪 测试5: 再次发送烟雾警报（已在警报状态，不应重复弹窗）")
    print("=" * 60)
    print("📌 预期：不弹窗，但在listWidget_c21中显示")
    send_smoke_alarm(client, level=3, message="检测到烟雾！当前TVOC浓度: 0.9 mg/m³")
    print("⏳ 等待3秒...\n")
    time.sleep(3)
    
    print("=" * 60)
    print("🧪 测试6: 等待警报超时（默认10秒）")
    print("=" * 60)
    print("⏳ 等待12秒（超过10秒超时时间）...")
    time.sleep(12)
    print("📌 预期：警报已超时并自动解除\n")
    
    print("=" * 60)
    print("🧪 测试7: 超时后再次发送烟雾警报（应再次弹窗）")
    print("=" * 60)
    print("📌 预期：再次弹出烟雾警报对话框")
    send_smoke_alarm(client, level=3, message="检测到烟雾！当前TVOC浓度: 1.2 mg/m³")
    print("⏳ 等待3秒...\n")
    time.sleep(3)
    
    print("=" * 60)
    print("🧪 测试8: 发送正常传感器数据（TVOC数据不触发警报）")
    print("=" * 60)
    print("📌 预期：正常显示数据，不触发警报")
    send_sensor_data(client, temp=25.0, hum=50.0, tvoc=0.3)
    print("⏳ 等待2秒...")
    time.sleep(2)
    send_sensor_data(client, temp=26.0, hum=52.0, tvoc=0.8)
    print("⏳ 等待2秒...\n")
    time.sleep(2)

def main():
    print("\n" + "=" * 60)
    print("🔬 湿度和烟雾警报测试脚本")
    print("=" * 60)
    print(f"📡 MQTT服务器: {BROKER}:{PORT}")
    print(f"📌 湿度警报主题: {TOPIC_HUMIDITY}")
    print(f"📌 烟雾警报主题: {TOPIC_SMOKE}")
    print(f"📌 传感器数据主题: {TOPIC_SENSOR}")
    print("=" * 60)
    
    # 创建MQTT客户端
    client = mqtt.Client()
    client.on_connect = on_connect
    
    try:
        # 连接到MQTT服务器
        print("\n🔌 正在连接到MQTT服务器...")
        client.connect(BROKER, PORT, 60)
        client.loop_start()
        time.sleep(2)  # 等待连接建立
        
        # 测试湿度连续接收判断
        test_humidity_continuous_alarm(client)
        
        # 测试烟雾MQTT警报
        test_smoke_mqtt_alarm(client)
        
        print("=" * 60)
        print("✅ 测试完成！")
        print("=" * 60)
        print("\n📋 总结：")
        print("1. 湿度警报：第1次不显示，5秒内第2次才弹窗并显示（仅一次）")
        print("2. 烟雾警报：通过MQTT消息触发，首次弹窗，状态不变不重复弹窗")
        print("3. 警报超时：10秒无新消息后自动解除，可再次触发")
        print("4. 传感器数据：TVOC数据正常显示，不触发本地警报判断")
        print("=" * 60)
        
    except Exception as e:
        print(f"❌ 错误: {e}")
    
    finally:
        client.loop_stop()
        client.disconnect()
        print("\n👋 测试结束\n")

if __name__ == "__main__":
    main()

