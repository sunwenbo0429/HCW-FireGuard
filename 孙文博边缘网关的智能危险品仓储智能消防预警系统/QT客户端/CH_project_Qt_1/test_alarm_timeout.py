# -*- coding: utf-8 -*-
"""
警报超时测试脚本
测试警报自动解除功能（30秒超时）
"""

import paho.mqtt.client as mqtt
import json
import time

MQTT_BROKER = "broker.emqx.io"
MQTT_PORT = 1883

def main():
    print("=" * 60)
    print("警报超时测试 - 测试30秒自动解除功能")
    print("=" * 60)
    
    client = mqtt.Client()
    
    try:
        print(f"\n正在连接到MQTT服务器: {MQTT_BROKER}:{MQTT_PORT}")
        client.connect(MQTT_BROKER, MQTT_PORT)
        print("✓ 连接成功！\n")
        
        # 发送一个测试警报
        print("[步骤1] 发送测试警报...")
        alarm_data = {
            "alarm_type": "gas_leak",
            "level": 1,
            "value": 85.0,
            "message": "测试警报（将在30秒后自动解除）",
            "timestamp": time.strftime("%Y-%m-%dT%H:%M:%SZ")
        }
        client.publish("home/alarm/gas_leak", json.dumps(alarm_data))
        print(f"✓ 已发送警报: {alarm_data['message']}")
        
        print("\n[步骤2] 等待35秒，观察警报自动解除...")
        print("请在Qt程序中观察：")
        print("  - 警报应该立即显示")
        print("  - 30秒后警报应该自动解除")
        print("  - MQTT消息框应该显示解除消息\n")
        
        for i in range(35):
            print(f"等待中... {i+1}/35 秒", end="\r")
            time.sleep(1)
        
        print("\n\n[步骤3] 超时时间已过！")
        print("✓ 警报应该已自动解除")
        print("✓ 请在Qt程序的MQTT消息框中查看自动解除消息")
        
        print("\n" + "=" * 60)
        print("测试完成！")
        print("=" * 60)
        
    except Exception as e:
        print(f"❌ 错误: {e}")
    finally:
        client.disconnect()

if __name__ == "__main__":
    main()

