#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
QT多端同步功能测试脚本
用于测试QT程序接收MQTT控制命令并自动同步开关状态
"""

import paho.mqtt.client as mqtt
import json
import time
import sys

# MQTT配置
BROKER = "120.55.7.128"
PORT = 1883
TOPIC = "home/control/command"

# 颜色输出
class Colors:
    HEADER = '\033[95m'
    OKBLUE = '\033[94m'
    OKCYAN = '\033[96m'
    OKGREEN = '\033[92m'
    WARNING = '\033[93m'
    FAIL = '\033[91m'
    ENDC = '\033[0m'
    BOLD = '\033[1m'
    UNDERLINE = '\033[4m'

def print_header(text):
    print(f"\n{Colors.HEADER}{Colors.BOLD}{'='*60}{Colors.ENDC}")
    print(f"{Colors.HEADER}{Colors.BOLD}{text:^60}{Colors.ENDC}")
    print(f"{Colors.HEADER}{Colors.BOLD}{'='*60}{Colors.ENDC}\n")

def print_success(text):
    print(f"{Colors.OKGREEN}✅ {text}{Colors.ENDC}")

def print_info(text):
    print(f"{Colors.OKCYAN}ℹ️  {text}{Colors.ENDC}")

def print_warning(text):
    print(f"{Colors.WARNING}⚠️  {text}{Colors.ENDC}")

def print_error(text):
    print(f"{Colors.FAIL}❌ {text}{Colors.ENDC}")

def print_command(cmd_dict):
    print(f"{Colors.OKBLUE}📤 发送命令:{Colors.ENDC}")
    print(f"   {json.dumps(cmd_dict, ensure_ascii=False, indent=2)}")

# MQTT回调函数
def on_connect(client, userdata, flags, rc):
    if rc == 0:
        print_success(f"已连接到MQTT服务器 {BROKER}:{PORT}")
    else:
        print_error(f"连接失败，错误码: {rc}")
        sys.exit(1)

def on_publish(client, userdata, mid):
    print_info(f"消息已发布 (mid: {mid})")

def on_disconnect(client, userdata, rc):
    if rc != 0:
        print_warning("意外断开连接")

# 创建MQTT客户端
print_header("QT多端同步功能测试")
print_info(f"MQTT Broker: {BROKER}:{PORT}")
print_info(f"主题: {TOPIC}")

client = mqtt.Client("PythonTestClient_QT_Sync")
client.on_connect = on_connect
client.on_publish = on_publish
client.on_disconnect = on_disconnect

# 连接服务器
print_info(f"正在连接到 {BROKER}:{PORT}...")
try:
    client.connect(BROKER, PORT, 60)
    client.loop_start()
    time.sleep(1)
except Exception as e:
    print_error(f"连接失败: {e}")
    sys.exit(1)

def send_command(description, command_dict, wait_time=2):
    """发送MQTT命令并等待"""
    print(f"\n{Colors.BOLD}测试: {description}{Colors.ENDC}")
    print_command(command_dict)
    
    result = client.publish(TOPIC, json.dumps(command_dict))
    
    if result.rc == mqtt.MQTT_ERR_SUCCESS:
        print_success("命令已发送")
        print_info(f"等待 {wait_time} 秒观察QT界面...")
        time.sleep(wait_time)
    else:
        print_error(f"发送失败，错误码: {result.rc}")

# ============================================================================
# 测试用例
# ============================================================================

try:
    # 测试1: 一级响应 - 警报灯
    print_header("测试 1: 一级响应 - 警报灯")
    print_info("预期: QT的shuButton11开关自动切换到右边(开启)")
    print_info("预期: listWidget_c21显示 '🔔 警报灯已开启 (多端同步)'")
    
    send_command("打开警报灯", {"open_alarm_light": True}, 3)
    
    input(f"\n{Colors.WARNING}请检查QT界面，按Enter继续...{Colors.ENDC}")
    
    send_command("关闭警报灯", {"open_alarm_light": False}, 3)
    
    input(f"\n{Colors.WARNING}请检查QT界面，按Enter继续...{Colors.ENDC}")
    
    # 测试2: 一级响应 - 上传警报
    print_header("测试 2: 一级响应 - 上传警报")
    print_info("预期: QT的shuButton12开关自动切换")
    print_info("预期: listWidget_c21显示 '📤 上传警报已开启 (多端同步)'")
    
    send_command("打开上传警报", {"upload_alarm": True}, 3)
    
    input(f"\n{Colors.WARNING}请检查QT界面，按Enter继续...{Colors.ENDC}")
    
    # 测试3: 一级响应批量控制
    print_header("测试 3: 一级响应 - 批量控制")
    print_info("预期: 两个开关同时切换")
    
    send_command("一级响应全开", {
        "open_alarm_light": True,
        "upload_alarm": True
    }, 3)
    
    input(f"\n{Colors.WARNING}请检查QT界面，按Enter继续...{Colors.ENDC}")
    
    send_command("一级响应全关", {
        "open_alarm_light": False,
        "upload_alarm": False
    }, 3)
    
    input(f"\n{Colors.WARNING}请检查QT界面，按Enter继续...{Colors.ENDC}")
    
    # 测试4: 二级响应
    print_header("测试 4: 二级响应")
    print_info("预期: shuButton21-24开关自动切换")
    print_info("预期: listWidget_c22显示二级响应信息")
    
    send_command("二级响应 - 关闭通风", {"close_ventilation": True}, 2)
    send_command("二级响应 - 关闭管道", {"close_pipeline": True}, 2)
    send_command("二级响应 - 打开报警", {"open_secondary_alarm": True}, 2)
    send_command("二级响应 - 打开灭火器", {"open_fire_extinguisher": True}, 2)
    
    input(f"\n{Colors.WARNING}请检查QT界面，按Enter继续...{Colors.ENDC}")
    
    send_command("二级响应全关", {
        "close_ventilation": False,
        "close_pipeline": False,
        "open_secondary_alarm": False,
        "open_fire_extinguisher": False
    }, 3)
    
    input(f"\n{Colors.WARNING}请检查QT界面，按Enter继续...{Colors.ENDC}")
    
    # 测试5: 三级响应
    print_header("测试 5: 三级响应")
    print_info("预期: shuButton31-34开关自动切换")
    print_info("预期: listWidget_c23显示三级响应信息")
    
    send_command("三级响应 - 打开报警器", {"open_tertiary_alarm": True}, 2)
    send_command("三级响应 - 打开报警灯", {"open_tertiary_light": True}, 2)
    send_command("三级响应 - 打开震动", {"open_alarm_vibration": True}, 2)
    send_command("三级响应 - 加大灭火器", {"increase_fire_extinguisher": True}, 2)
    
    input(f"\n{Colors.WARNING}请检查QT界面，按Enter继续...{Colors.ENDC}")
    
    send_command("三级响应全关", {
        "open_tertiary_alarm": False,
        "open_tertiary_light": False,
        "open_alarm_vibration": False,
        "increase_fire_extinguisher": False
    }, 3)
    
    input(f"\n{Colors.WARNING}请检查QT界面，按Enter继续...{Colors.ENDC}")
    
    # 测试6: 全部控制
    print_header("测试 6: 所有10个开关批量控制")
    print_info("预期: 所有10个开关同时切换到开启状态")
    
    send_command("全部开启", {
        "open_alarm_light": True,
        "upload_alarm": True,
        "close_ventilation": True,
        "close_pipeline": True,
        "open_secondary_alarm": True,
        "open_fire_extinguisher": True,
        "open_tertiary_alarm": True,
        "open_tertiary_light": True,
        "open_alarm_vibration": True,
        "increase_fire_extinguisher": True
    }, 5)
    
    input(f"\n{Colors.WARNING}请检查QT界面是否全部开启，按Enter继续...{Colors.ENDC}")
    
    send_command("全部关闭", {
        "open_alarm_light": False,
        "upload_alarm": False,
        "close_ventilation": False,
        "close_pipeline": False,
        "open_secondary_alarm": False,
        "open_fire_extinguisher": False,
        "open_tertiary_alarm": False,
        "open_tertiary_light": False,
        "open_alarm_vibration": False,
        "increase_fire_extinguisher": False
    }, 5)
    
    input(f"\n{Colors.WARNING}请检查QT界面是否全部关闭，按Enter继续...{Colors.ENDC}")
    
    # 测试7: 快速切换测试
    print_header("测试 7: 快速切换 (压力测试)")
    print_info("测试QT能否处理快速的状态变化")
    
    print_info("快速切换警报灯 10次...")
    for i in range(10):
        send_command(f"切换 {i+1}/10", {"open_alarm_light": i % 2 == 0}, 0.5)
    
    print_success("快速切换测试完成")
    input(f"\n{Colors.WARNING}请检查QT是否正常响应，按Enter继续...{Colors.ENDC}")
    
    # 测试完成
    print_header("测试完成")
    print_success("所有测试用例执行完毕！")
    print_info("请检查以下内容:")
    print(f"  {Colors.OKBLUE}1. QT开关是否正确同步{Colors.ENDC}")
    print(f"  {Colors.OKBLUE}2. listWidget是否显示 '(多端同步)' 标记{Colors.ENDC}")
    print(f"  {Colors.OKBLUE}3. 控制台是否有详细日志{Colors.ENDC}")
    print(f"  {Colors.OKBLUE}4. 没有错误或崩溃{Colors.ENDC}")
    
except KeyboardInterrupt:
    print_warning("\n\n测试被用户中断")
except Exception as e:
    print_error(f"\n\n测试过程中出错: {e}")
    import traceback
    traceback.print_exc()
finally:
    print_info("\n正在断开MQTT连接...")
    client.loop_stop()
    client.disconnect()
    print_success("已断开连接")
    print(f"\n{Colors.BOLD}测试结束{Colors.ENDC}\n")

