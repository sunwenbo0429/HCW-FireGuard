#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
警报单次弹窗测试脚本
测试：警报期间只弹一个弹窗，并在对应的listWidget中显示

测试场景：
1. 发送气体警报 -> 首次弹窗，显示在listWidget_c21
2. 再次发送气体警报 -> 不弹窗，但显示在listWidget_c21
3. 等待30秒超时后再发送 -> 重新弹窗
4. 测试湿度警报 -> 显示在listWidget_c22
5. 测试温度警报 -> 显示在listWidget_c23
"""

import paho.mqtt.client as mqtt
import json
import time

# MQTT配置
BROKER = "broker.emqx.io"
PORT = 1883
TOPIC_GAS = "home/alarm/gas_leak"
TOPIC_HUMIDITY = "home/alarm/humidity"
TOPIC_TEMPERATURE = "home/alarm/temperature"

def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print("✅ 已连接到MQTT服务器")
    else:
        print(f"❌ 连接失败，错误码: {rc}")

def send_gas_alarm(client, level=1, value=150.0):
    """发送气体泄漏警报"""
    data = {
        "message": "检测到气体泄漏！",
        "level": level,
        "value": value,
        "timestamp": int(time.time() * 1000)
    }
    client.publish(TOPIC_GAS, json.dumps(data))
    print(f"📤 发送气体警报: level={level}, value={value} ppm")

def send_humidity_alarm(client, level=1, value=85.0):
    """发送湿度警报"""
    data = {
        "message": "湿度异常！",
        "level": level,
        "value": value,
        "timestamp": int(time.time() * 1000)
    }
    client.publish(TOPIC_HUMIDITY, json.dumps(data))
    print(f"📤 发送湿度警报: level={level}, value={value}%")

def send_temperature_alarm(client, level=2, value=55.0):
    """发送温度警报"""
    data = {
        "message": "温度异常！",
        "level": level,
        "value": value,
        "timestamp": int(time.time() * 1000)
    }
    client.publish(TOPIC_TEMPERATURE, json.dumps(data))
    print(f"📤 发送温度警报: level={level}, value={value}°C")

def main():
    print("=" * 60)
    print("🧪 警报单次弹窗测试")
    print("=" * 60)
    
    # 创建MQTT客户端
    client = mqtt.Client(client_id="alarm_test_client")
    client.on_connect = on_connect
    
    try:
        # 连接到MQTT服务器
        print(f"🔗 正在连接到 {BROKER}:{PORT}...")
        client.connect(BROKER, PORT, 60)
        client.loop_start()
        time.sleep(2)
        
        print("\n" + "=" * 60)
        print("测试1: 气体警报首次弹窗")
        print("=" * 60)
        print("📌 预期：弹出警报对话框，并在listWidget_c21中显示")
        send_gas_alarm(client, level=1, value=150.0)
        time.sleep(3)
        
        print("\n" + "=" * 60)
        print("测试2: 气体警报重复发送（不应再弹窗）")
        print("=" * 60)
        print("📌 预期：不弹窗，但在listWidget_c21中显示新消息")
        for i in range(3):
            send_gas_alarm(client, level=1, value=150.0 + i * 10)
            time.sleep(2)
        
        print("\n" + "=" * 60)
        print("测试3: 湿度警报（首次弹窗）")
        print("=" * 60)
        print("📌 预期：弹出湿度警报对话框，并在listWidget_c22中显示")
        send_humidity_alarm(client, level=2, value=85.0)
        time.sleep(3)
        
        print("\n" + "=" * 60)
        print("测试4: 湿度警报重复发送（不应再弹窗）")
        print("=" * 60)
        print("📌 预期：不弹窗，但在listWidget_c22中显示新消息")
        for i in range(2):
            send_humidity_alarm(client, level=2, value=85.0 + i * 2)
            time.sleep(2)
        
        print("\n" + "=" * 60)
        print("测试5: 温度警报（首次弹窗）")
        print("=" * 60)
        print("📌 预期：弹出温度警报对话框，并在listWidget_c23中显示")
        send_temperature_alarm(client, level=2, value=55.0)
        time.sleep(3)
        
        print("\n" + "=" * 60)
        print("测试6: 温度警报重复发送（不应再弹窗）")
        print("=" * 60)
        print("📌 预期：不弹窗，但在listWidget_c23中显示新消息")
        for i in range(2):
            send_temperature_alarm(client, level=2, value=55.0 + i * 2)
            time.sleep(2)
        
        print("\n" + "=" * 60)
        print("测试7: 等待警报超时（30秒）")
        print("=" * 60)
        print("📌 预期：30秒后警报自动解除，弹窗标志重置")
        print("⏳ 等待35秒...")
        for i in range(35):
            print(f"   剩余 {35-i} 秒...", end="\r")
            time.sleep(1)
        print("\n")
        
        print("\n" + "=" * 60)
        print("测试8: 超时后重新发送气体警报（应重新弹窗）")
        print("=" * 60)
        print("📌 预期：弹出新的警报对话框（因为已超时重置）")
        send_gas_alarm(client, level=1, value=200.0)
        time.sleep(3)
        
        print("\n" + "=" * 60)
        print("✅ 所有测试完成！")
        print("=" * 60)
        print("\n📋 验证清单：")
        print("  ✓ 气体警报显示在 listWidget_c21")
        print("  ✓ 湿度警报显示在 listWidget_c22")
        print("  ✓ 温度警报显示在 listWidget_c23")
        print("  ✓ 每种警报首次弹窗一次")
        print("  ✓ 重复警报不再弹窗")
        print("  ✓ 超时后重置可再次弹窗")
        
    except KeyboardInterrupt:
        print("\n\n⚠️  测试被用户中断")
    except Exception as e:
        print(f"\n❌ 错误: {e}")
    finally:
        client.loop_stop()
        client.disconnect()
        print("\n🔌 已断开MQTT连接")

if __name__ == "__main__":
    main()

