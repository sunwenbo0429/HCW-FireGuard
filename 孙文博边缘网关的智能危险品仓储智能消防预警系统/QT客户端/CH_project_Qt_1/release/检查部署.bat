@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

echo ========================================
echo   CH_project_Qt_1 部署文件检查
echo ========================================
echo.

set "MISSING=0"
set "CHECKED=0"

:: 检查主程序
call :CheckFile "CH_project_Qt_1.exe"

:: 检查核心 Qt DLL
echo.
echo 检查核心 Qt 库...
call :CheckFile "Qt6Core.dll"
call :CheckFile "Qt6Gui.dll"
call :CheckFile "Qt6Widgets.dll"
call :CheckFile "Qt6Network.dll"
call :CheckFile "Qt6Mqtt.dll"

:: 检查编译器运行时
echo.
echo 检查编译器运行时...
call :CheckFile "libgcc_s_seh-1.dll"
call :CheckFile "libstdc++-6.dll"
call :CheckFile "libwinpthread-1.dll"

:: 检查关键插件目录
echo.
echo 检查插件目录...
call :CheckDir "platforms"
call :CheckFile "platforms\qwindows.dll"

echo.
echo ========================================
echo   检查完成
echo ========================================
echo 已检查文件数: !CHECKED!
echo 缺失文件数: !MISSING!
echo.

if !MISSING! equ 0 (
    echo [成功] 所有必需文件都已就绪！
    echo 程序可以正常运行。
) else (
    echo [警告] 发现缺失文件！
    echo 请运行 windeployqt 重新部署依赖项。
    echo.
    echo 命令示例：
    echo windeployqt CH_project_Qt_1.exe
)

echo.
pause
goto :eof

:CheckFile
set /a CHECKED+=1
if exist "%~1" (
    echo [OK] %~1
) else (
    echo [缺失] %~1
    set /a MISSING+=1
)
goto :eof

:CheckDir
set /a CHECKED+=1
if exist "%~1" (
    echo [OK] %~1\
) else (
    echo [缺失] %~1\
    set /a MISSING+=1
)
goto :eof

