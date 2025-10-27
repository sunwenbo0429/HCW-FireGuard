#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
烟雾警报功能测试脚本
用于测试 home/alarm/smoke 主题的警报功能
警报消息会显示在 widget2 的 listWidget_c21 中
"""

import paho.mqtt.client as mqtt
import json
import time
import sys

# MQTT服务器配置
MQTT_BROKER = "test.mosquitto.org"
MQTT_PORT = 1883
MQTT_TOPIC = "home/alarm/smoke"

def on_connect(client, userdata, flags, rc):
    """连接回调"""
    if rc == 0:
        print("✓ 成功连接到MQTT服务器")
        print(f"  主题: {MQTT_TOPIC}")
        print("-" * 50)
    else:
        print(f"✗ 连接失败，返回码: {rc}")

def on_publish(client, userdata, mid):
    """发布回调"""
    print(f"  消息已发送 (mid: {mid})")

def send_alarm(client, alarm_type):
    """发送警报消息"""
    message = {
        "smoke": alarm_type
    }
    
    payload = json.dumps(message)
    print(f"\n📤 发送消息:")
    print(f"  主题: {MQTT_TOPIC}")
    print(f"  内容: {payload}")
    
    result = client.publish(MQTT_TOPIC, payload, qos=1)
    
    if result.rc == mqtt.MQTT_ERR_SUCCESS:
        print("  状态: ✓ 发送成功")
    else:
        print(f"  状态: ✗ 发送失败 (错误码: {result.rc})")
    
    return result

def test_smoke_alarm():
    """测试烟雾警报功能"""
    print("=" * 50)
    print("🧪 烟雾警报功能测试")
    print("=" * 50)
    
    # 创建MQTT客户端
    client = mqtt.Client(client_id="smoke_alarm_test")
    client.on_connect = on_connect
    client.on_publish = on_publish
    
    try:
        print("\n正在连接到MQTT服务器...")
        client.connect(MQTT_BROKER, MQTT_PORT, 60)
        client.loop_start()
        
        # 等待连接建立
        time.sleep(2)
        
        print("\n" + "=" * 50)
        print("测试步骤:")
        print("=" * 50)
        
        # 测试1: 触发警报
        print("\n[测试 1] 触发烟雾警报 (detected)")
        send_alarm(client, "detected")
        print("  → 应该在 widget2 的 listWidget_c21 中显示警报消息")
        time.sleep(3)
        
        # 测试2: 清除警报
        print("\n[测试 2] 清除烟雾警报 (clean)")
        send_alarm(client, "clean")
        print("  → 应该在 listWidget_c21 中显示清除消息")
        time.sleep(3)
        
        # 测试3: 再次触发警报
        print("\n[测试 3] 再次触发警报 (detected)")
        send_alarm(client, "detected")
        print("  → 应该在 listWidget_c21 中再次显示警报消息")
        time.sleep(3)
        
        # 测试4: 再次清除警报
        print("\n[测试 4] 再次清除警报 (clean)")
        send_alarm(client, "clean")
        print("  → 应该在 listWidget_c21 中再次显示清除消息")
        time.sleep(2)
        
        # 测试5: 连续触发多次
        print("\n[测试 5] 连续触发多次警报")
        for i in range(3):
            print(f"\n  第 {i+1} 轮:")
            print("  - 触发警报...")
            send_alarm(client, "detected")
            time.sleep(2)
            print("  - 清除警报...")
            send_alarm(client, "clean")
            time.sleep(2)
        
        print("\n" + "=" * 50)
        print("✓ 测试完成！")
        print("=" * 50)
        print("\n预期结果:")
        print("1. 收到 'detected' 时，在 widget2 的 listWidget_c21 中显示:")
        print("   [时间] 🚨 烟雾警报！检测到烟雾！")
        print("2. 收到 'clean' 时，在 listWidget_c21 中显示:")
        print("   [时间] ✓ 烟雾警报解除，恢复正常")
        print("3. 消息会自动滚动到底部")
        print("4. 所有警报消息都会按时间顺序显示在 listWidget_c21 中")
        print("5. 注意：需要切换到控制界面（widget2）查看 listWidget_c21")
        
    except Exception as e:
        print(f"\n✗ 错误: {e}")
    finally:
        client.loop_stop()
        client.disconnect()
        print("\n✓ 已断开连接")

def interactive_mode():
    """交互模式"""
    print("=" * 50)
    print("🎮 烟雾警报交互测试模式")
    print("=" * 50)
    
    client = mqtt.Client(client_id="smoke_alarm_interactive")
    client.on_connect = on_connect
    client.on_publish = on_publish
    
    try:
        print("\n正在连接到MQTT服务器...")
        client.connect(MQTT_BROKER, MQTT_PORT, 60)
        client.loop_start()
        time.sleep(2)
        
        print("\n命令:")
        print("  d 或 detected - 触发警报")
        print("  c 或 clean    - 清除警报")
        print("  q 或 quit     - 退出")
        print("-" * 50)
        print("提示：消息会显示在 widget2 的 listWidget_c21 中")
        print("-" * 50)
        
        while True:
            cmd = input("\n请输入命令: ").strip().lower()
            
            if cmd in ['q', 'quit', 'exit']:
                print("退出...")
                break
            elif cmd in ['d', 'detected']:
                send_alarm(client, "detected")
            elif cmd in ['c', 'clean']:
                send_alarm(client, "clean")
            else:
                print("无效命令！请输入 d/c/q")
        
    except KeyboardInterrupt:
        print("\n\n用户中断")
    except Exception as e:
        print(f"\n✗ 错误: {e}")
    finally:
        client.loop_stop()
        client.disconnect()
        print("\n✓ 已断开连接")

if __name__ == "__main__":
    print("\n选择模式:")
    print("1. 自动测试模式 (默认)")
    print("2. 交互模式")
    
    if len(sys.argv) > 1 and sys.argv[1] == "interactive":
        interactive_mode()
    else:
        # 检查是否有参数
        choice = input("\n请选择 (1/2) [1]: ").strip()
        
        if choice == "2":
            interactive_mode()
        else:
            test_smoke_alarm()

