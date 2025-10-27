# -*- coding: utf-8 -*-
"""
温度警报测试脚本
测试主题: home/alarm/temperature
"""

import paho.mqtt.client as mqtt
import json
import time

MQTT_BROKER = "broker.emqx.io"
MQTT_PORT = 1883
TOPIC = "home/alarm/temperature"

def main():
    print("=" * 50)
    print("温度警报测试")
    print("=" * 50)
    
    client = mqtt.Client()
    
    try:
        print(f"\n正在连接到MQTT服务器: {MQTT_BROKER}:{MQTT_PORT}")
        client.connect(MQTT_BROKER, MQTT_PORT)
        print("✓ 连接成功！\n")
        
        # 发送温度警报
        print("[测试] 发送温度过高警报...")
        alarm_data = {
            "alarm_type": "temperature",
            "level": 2,
            "value": 85.5,
            "threshold": 80.0,
            "message": "温度过高警报！",
            "timestamp": time.strftime("%Y-%m-%dT%H:%M:%SZ")
        }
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

