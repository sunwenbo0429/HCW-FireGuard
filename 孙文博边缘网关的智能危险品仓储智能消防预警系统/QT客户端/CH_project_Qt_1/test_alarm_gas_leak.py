# -*- coding: utf-8 -*-
"""
气体泄漏警报测试脚本
测试主题: home/alarm/gas_leak
"""

import paho.mqtt.client as mqtt
import json
import time

MQTT_BROKER = "broker.emqx.io"
MQTT_PORT = 1883
TOPIC = "home/alarm/gas_leak"

def main():
    print("=" * 50)
    print("气体泄漏警报测试")
    print("=" * 50)
    
    client = mqtt.Client()
    
    try:
        print(f"\n正在连接到MQTT服务器: {MQTT_BROKER}:{MQTT_PORT}")
        client.connect(MQTT_BROKER, MQTT_PORT)
        print("✓ 连接成功！\n")
        
        # 测试1: 一级警报
        print("[测试1] 发送一级警报（轻微泄漏）...")
        alarm_data = {
            "alarm_type": "gas_leak",
            "level": 1,
            "value": 85.5,
            "threshold": 80.0,
            "message": "检测到轻微气体泄漏！",
            "timestamp": time.strftime("%Y-%m-%dT%H:%M:%SZ")
        }
        client.publish(TOPIC, json.dumps(alarm_data))
        print(f"✓ 已发送: {json.dumps(alarm_data, ensure_ascii=False)}")
        time.sleep(3)
        
        # 测试2: 二级警报
        print("\n[测试2] 发送二级警报（中度泄漏）...")
        alarm_data["level"] = 2
        alarm_data["value"] = 120.0
        alarm_data["message"] = "气体泄漏浓度升高！"
        alarm_data["timestamp"] = time.strftime("%Y-%m-%dT%H:%M:%SZ")
        client.publish(TOPIC, json.dumps(alarm_data))
        print(f"✓ 已发送: {json.dumps(alarm_data, ensure_ascii=False)}")
        time.sleep(3)
        
        # 测试3: 三级警报
        print("\n[测试3] 发送三级警报（严重泄漏）...")
        alarm_data["level"] = 3
        alarm_data["value"] = 200.0
        alarm_data["message"] = "严重气体泄漏！请立即疏散！"
        alarm_data["timestamp"] = time.strftime("%Y-%m-%dT%H:%M:%SZ")
        client.publish(TOPIC, json.dumps(alarm_data))
        print(f"✓ 已发送: {json.dumps(alarm_data, ensure_ascii=False)}")
        
        print("\n" + "=" * 50)
        print("测试完成！请在Qt程序中查看警报弹窗")
        print("=" * 50)
        
    except Exception as e:
        print(f"❌ 错误: {e}")
    finally:
        client.disconnect()

if __name__ == "__main__":
    main()

