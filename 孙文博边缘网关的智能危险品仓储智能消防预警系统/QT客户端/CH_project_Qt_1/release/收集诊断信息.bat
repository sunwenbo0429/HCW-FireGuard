@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

set "OUTPUT_FILE=diagnostic_info_%date:~0,4%%date:~5,2%%date:~8,2%_%time:~0,2%%time:~3,2%%time:~6,2%.txt"
set "OUTPUT_FILE=!OUTPUT_FILE: =0!"

echo ========================================
echo   CH_project_Qt_1 诊断信息收集
echo ========================================
echo.
echo 正在收集系统和程序信息...
echo 输出文件: %OUTPUT_FILE%
echo.

(
    echo ========================================
    echo   CH_project_Qt_1 诊断信息
    echo   生成时间: %date% %time%
    echo ========================================
    echo.
    
    echo [1] 系统信息
    echo ----------------------------------------
    systeminfo | findstr /C:"OS 名称" /C:"OS 版本" /C:"系统类型" /C:"处理器"
    echo.
    
    echo [2] 程序文件检查
    echo ----------------------------------------
    if exist "CH_project_Qt_1.exe" (
        echo [OK] 主程序存在
        dir "CH_project_Qt_1.exe" | findstr "CH_project_Qt_1.exe"
    ) else (
        echo [错误] 主程序不存在！
    )
    echo.
    
    echo [3] Qt 核心库检查
    echo ----------------------------------------
    for %%f in (Qt6Core.dll Qt6Gui.dll Qt6Widgets.dll Qt6Network.dll Qt6Mqtt.dll) do (
        if exist "%%f" (
            echo [OK] %%f
        ) else (
            echo [缺失] %%f
        )
    )
    echo.
    
    echo [4] 运行时库检查
    echo ----------------------------------------
    for %%f in (libgcc_s_seh-1.dll libstdc++-6.dll libwinpthread-1.dll) do (
        if exist "%%f" (
            echo [OK] %%f
        ) else (
            echo [缺失] %%f
        )
    )
    echo.
    
    echo [5] 插件目录检查
    echo ----------------------------------------
    for %%d in (platforms styles iconengines imageformats) do (
        if exist "%%d" (
            echo [OK] %%d\
            dir /b "%%d" 2>nul | findstr /v "^$"
        ) else (
            echo [缺失] %%d\
        )
    )
    echo.
    
    echo [6] 网络连接测试
    echo ----------------------------------------
    echo 测试到 MQTT Broker 的连接...
    ping -n 1 broker.emqx.io >nul 2>&1
    if !errorlevel! equ 0 (
        echo [OK] 可以连接到 broker.emqx.io
    ) else (
        echo [警告] 无法连接到 broker.emqx.io
    )
    echo.
    
    echo [7] 环境变量
    echo ----------------------------------------
    echo PATH=%PATH%
    echo.
    
    echo [8] 当前目录文件列表
    echo ----------------------------------------
    dir /b
    echo.
    
    echo ========================================
    echo   诊断信息收集完成
    echo ========================================
) > "%OUTPUT_FILE%"

echo.
echo [完成] 诊断信息已保存到: %OUTPUT_FILE%
echo.
echo 您可以将此文件发送给技术支持以获得帮助。
echo.
pause

