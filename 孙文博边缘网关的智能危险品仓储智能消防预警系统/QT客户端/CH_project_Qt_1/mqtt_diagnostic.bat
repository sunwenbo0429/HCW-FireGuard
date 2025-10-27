@echo off
chcp 65001 >nul
echo ================================================
echo MQTT诊断工具
echo ================================================
echo.

:: 检查mosquitto是否运行
echo [1/5] 检查MQTT服务器状态...
netstat -ano | findstr :1883 >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo ✓ MQTT服务器正在运行 ^(端口1883^)
    netstat -ano | findstr :1883
) else (
    echo ❌ MQTT服务器未运行或端口1883未监听
    echo    请启动Mosquitto或其他MQTT服务器
)
echo.

:: 检查mosquitto_pub是否可用
echo [2/5] 检查Mosquitto客户端工具...
where mosquitto_pub >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo ✓ mosquitto_pub 可用
    for /f "tokens=*" %%i in ('where mosquitto_pub') do echo    路径: %%i
) else (
    echo ❌ mosquitto_pub 不可用
    echo    下载地址: https://mosquitto.org/download/
)
echo.

where mosquitto_sub >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo ✓ mosquitto_sub 可用
) else (
    echo ❌ mosquitto_sub 不可用
)
echo.

:: 检查Python和paho-mqtt
echo [3/5] 检查Python环境...
where python >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo ✓ Python 可用
    python --version
    
    echo    检查 paho-mqtt 模块...
    python -c "import paho.mqtt.client" >nul 2>&1
    if %ERRORLEVEL% EQU 0 (
        echo    ✓ paho-mqtt 已安装
    ) else (
        echo    ❌ paho-mqtt 未安装
        echo       安装命令: pip install paho-mqtt
    )
) else (
    echo ❌ Python 不可用
)
echo.

:: 测试MQTT连接
echo [4/5] 测试MQTT服务器连接...
where mosquitto_pub >nul 2>&1
if %ERRORLEVEL% EQU 0 (
    echo 发送测试消息...
    mosquitto_pub -h localhost -p 1883 -t "diagnostic/test" -m "test" 2>nul
    if %ERRORLEVEL% EQU 0 (
        echo ✓ 成功连接到MQTT服务器
    ) else (
        echo ❌ 无法连接到MQTT服务器
        echo    可能原因：
        echo    - 服务器未运行
        echo    - 端口被占用
        echo    - 需要用户名密码认证
    )
) else (
    echo ⚠ 跳过（mosquitto_pub不可用）
)
echo.

:: 检查测试脚本
echo [5/5] 检查测试脚本...
if exist "test_mqtt_publish.py" (
    echo ✓ test_mqtt_publish.py 存在
) else (
    echo ❌ test_mqtt_publish.py 不存在
)

if exist "test_mqtt_publish.bat" (
    echo ✓ test_mqtt_publish.bat 存在
) else (
    echo ❌ test_mqtt_publish.bat 不存在
)
echo.

:: 总结
echo ================================================
echo 诊断完成
echo ================================================
echo.
echo 建议的测试步骤：
echo 1. 确保MQTT服务器正在运行
echo 2. 在Qt Creator中运行你的应用程序
echo 3. 点击"连接"按钮连接到MQTT服务器
echo 4. 使用以下命令发布测试数据：
echo.
echo    mosquitto_pub -h localhost -p 1883 -t "home/sensor/data" -m "{\"temp\":25.5,\"hum\":60.3}"
echo.
echo    或运行：python test_mqtt_publish.py
echo.
echo 5. 查看Qt应用程序的"应用程序输出"窗口
echo    应该看到详细的连接和订阅日志
echo.

pause

