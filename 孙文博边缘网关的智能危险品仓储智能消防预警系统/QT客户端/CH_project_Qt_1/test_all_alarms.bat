@echo off
chcp 65001 >nul
echo ========================================
echo 测试所有警报功能
echo ========================================

echo.
echo [1] 测试气体泄漏警报...
python test_alarm_gas_leak.py
timeout /t 2 >nul

echo.
echo [2] 测试温度警报...
python test_alarm_temperature.py
timeout /t 2 >nul

echo.
echo [3] 测试湿度警报...
python test_alarm_humidity.py
timeout /t 2 >nul

echo.
echo [4] 测试警报超时（需等待35秒）...
echo 按任意键开始超时测试，或按Ctrl+C跳过...
pause >nul
python test_alarm_timeout.py

echo.
echo ========================================
echo 所有测试完成！
echo ========================================
pause

