@echo off
chcp 65001 >nul
echo ========================================
echo Qt项目快速运行脚本
echo ========================================
echo.

:: 检查Release版本
if exist "release\CH_project_Qt_1.exe" (
    echo ✓ 找到Release版本，正在运行...
    echo.
    cd release
    start CH_project_Qt_1.exe
    echo 程序已启动！
    timeout /t 2 >nul
    exit
)

:: 检查Debug版本
if exist "build\Desktop_Qt_6_6_3_MinGW_64_bit-Debug\debug\CH_project_Qt_1.exe" (
    echo ✓ 找到Debug版本，正在运行...
    echo.
    echo 注意: Debug版本需要Qt环境
    echo.
    cd build\Desktop_Qt_6_6_3_MinGW_64_bit-Debug\debug
    start CH_project_Qt_1.exe
    echo 程序已启动！
    timeout /t 2 >nul
    exit
)

:: 未找到可执行文件
echo ✗ 错误：未找到可执行文件
echo.
echo 请先编译项目：
echo   1. 在Qt Creator中打开 CH_project_Qt_1.pro
echo   2. 构建 -^> 运行qmake
echo   3. 构建 -^> 构建项目 ^(Ctrl+B^)
echo.
echo 或运行 check_build.bat 检查编译状态
echo.
pause

