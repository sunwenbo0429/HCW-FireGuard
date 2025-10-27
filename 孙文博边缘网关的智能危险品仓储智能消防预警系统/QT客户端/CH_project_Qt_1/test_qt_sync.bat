@echo off
chcp 65001 >nul
echo.
echo ========================================
echo    QT多端同步功能测试
echo ========================================
echo.

REM 检查Python是否安装
python --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ❌ 错误: 未找到Python，请先安装Python
    echo.
    echo 下载地址: https://www.python.org/downloads/
    pause
    exit /b 1
)

echo ✅ Python已安装
python --version
echo.

REM 检查paho-mqtt是否安装
python -c "import paho.mqtt.client" >nul 2>&1
if %errorlevel% neq 0 (
    echo ⚠️  paho-mqtt未安装，正在安装...
    pip install paho-mqtt
    if %errorlevel% neq 0 (
        echo ❌ 安装失败，请手动执行: pip install paho-mqtt
        pause
        exit /b 1
    )
    echo ✅ paho-mqtt安装成功
    echo.
)

echo ========================================
echo 测试前准备
echo ========================================
echo.
echo 请确保:
echo   1. ✅ QT程序已启动
echo   2. ✅ QT已连接MQTT服务器 (120.55.7.128:1883)
echo   3. ✅ QT切换到"控制"页面
echo   4. ✅ 可以看到10个控制开关
echo.
pause
echo.

REM 运行测试脚本
echo ========================================
echo 开始测试...
echo ========================================
echo.
python test_qt_sync.py

if %errorlevel% neq 0 (
    echo.
    echo ❌ 测试过程中出现错误
    pause
    exit /b 1
)

echo.
echo ========================================
echo 测试完成！
echo ========================================
echo.
pause

