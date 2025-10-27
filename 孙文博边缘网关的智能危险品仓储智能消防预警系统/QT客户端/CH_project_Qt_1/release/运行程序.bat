@echo off
chcp 65001 >nul
echo ========================================
echo   CH_project_Qt_1 温湿度监控系统
echo ========================================
echo.
echo 正在启动应用程序...
echo.

start "" "%~dp0CH_project_Qt_1.exe"

if errorlevel 1 (
    echo.
    echo [错误] 程序启动失败！
    echo.
    echo 可能的原因：
    echo 1. 缺少必要的运行库
    echo 2. 程序文件损坏
    echo 3. 系统不兼容
    echo.
    echo 请查看 README.md 获取更多帮助信息。
    echo.
    pause
) else (
    echo 程序已启动！
    timeout /t 2 >nul
)

