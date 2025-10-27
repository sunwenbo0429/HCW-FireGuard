@echo off
chcp 65001 >nul
echo ========================================
echo 烟雾警报功能测试
echo ========================================
echo.
echo 提示：警报消息会显示在 widget2 的 listWidget_c21 中
echo 请先切换到控制界面查看效果
echo.

python test_smoke_alarm.py

echo.
pause

