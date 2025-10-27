@echo off
chcp 65001 >nul
echo ================================================
echo MQTT温湿度数据发布测试工具 (Mosquitto版本)
echo ================================================
echo.

:: ============ 配置区 ============
set MQTT_HOST=localhost
set MQTT_PORT=1883
set MQTT_TOPIC=home/sensor/data
set MQTT_USERNAME=
set MQTT_PASSWORD=

:: 检查mosquitto_pub是否存在
where mosquitto_pub >nul 2>&1
if %ERRORLEVEL% NEQ 0 (
    echo ❌ 错误: 未找到 mosquitto_pub 命令
    echo.
    echo 请安装 Mosquitto 客户端工具:
    echo 1. 下载: https://mosquitto.org/download/
    echo 2. 安装后添加到系统PATH环境变量
    echo.
    pause
    exit /b 1
)

echo ✓ 找到 mosquitto_pub 工具
echo.
echo MQTT配置:
echo   服务器: %MQTT_HOST%:%MQTT_PORT%
echo   主题: %MQTT_TOPIC%
echo.
echo 开始发布测试数据 (按 Ctrl+C 停止)...
echo ================================================
echo.

:: 发布测试数据
set counter=1

:loop
:: 生成随机温湿度数据
set /a temp_int=%RANDOM% %% 100 + 200
set /a hum_int=%RANDOM% %% 400 + 400

:: 构造JSON消息
set "message={\"temp\":%temp_int:~0,2%.%temp_int:~2,1%,\"hum\":%hum_int:~0,2%.%hum_int:~2,1%}"

:: 发布消息
echo [%time:~0,8%] #%counter% 发布: %message%

if "%MQTT_USERNAME%"=="" (
    mosquitto_pub -h %MQTT_HOST% -p %MQTT_PORT% -t "%MQTT_TOPIC%" -m "%message%"
) else (
    mosquitto_pub -h %MQTT_HOST% -p %MQTT_PORT% -t "%MQTT_TOPIC%" -m "%message%" -u "%MQTT_USERNAME%" -P "%MQTT_PASSWORD%"
)

if %ERRORLEVEL% NEQ 0 (
    echo ❌ 发布失败
) else (
    echo ✓ 发布成功
)

echo.

:: 等待2秒
timeout /t 2 /nobreak >nul

set /a counter+=1
goto loop

