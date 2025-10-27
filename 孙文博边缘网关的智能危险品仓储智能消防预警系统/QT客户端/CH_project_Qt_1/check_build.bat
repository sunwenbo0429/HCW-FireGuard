@echo off
chcp 65001 >nul
echo ========================================
echo Qt项目编译状态检查
echo ========================================
echo.

echo [1] 检查Debug版本可执行文件...
if exist "build\Desktop_Qt_6_6_3_MinGW_64_bit-Debug\debug\CH_project_Qt_1.exe" (
    echo ✓ Debug版本存在
    dir "build\Desktop_Qt_6_6_3_MinGW_64_bit-Debug\debug\CH_project_Qt_1.exe" | find ".exe"
) else (
    echo ✗ Debug版本不存在
)
echo.

echo [2] 检查Release版本可执行文件...
if exist "release\CH_project_Qt_1.exe" (
    echo ✓ Release版本存在
    dir "release\CH_project_Qt_1.exe" | find ".exe"
) else (
    echo ✗ Release版本不存在
)
echo.

echo [3] 检查Qt Creator配置文件...
if exist "CH_project_Qt_1.pro.user" (
    echo ✓ 配置文件存在
    echo    文件大小: 
    dir "CH_project_Qt_1.pro.user" | find ".pro.user"
) else (
    echo ✗ 配置文件不存在（需要重新配置）
)
echo.

echo [4] 检查项目文件...
if exist "CH_project_Qt_1.pro" (
    echo ✓ 项目文件存在
) else (
    echo ✗ 项目文件不存在
)
echo.

echo [5] 检查源代码文件...
set SOURCE_OK=1
if not exist "main.cpp" set SOURCE_OK=0
if not exist "widget.cpp" set SOURCE_OK=0
if not exist "widget.h" set SOURCE_OK=0

if %SOURCE_OK%==1 (
    echo ✓ 源代码文件完整
) else (
    echo ✗ 源代码文件缺失
)
echo.

echo [6] 检查Makefile...
if exist "Makefile" (
    echo ✓ Makefile存在（项目已运行过qmake）
) else (
    echo ✗ Makefile不存在（需要运行qmake）
)
echo.

echo ========================================
echo 建议操作：
echo ========================================
echo.

if exist "release\CH_project_Qt_1.exe" (
    echo 方案1: 直接运行Release版本
    echo   cd release
    echo   运行程序.bat
    echo.
)

if exist "build\Desktop_Qt_6_6_3_MinGW_64_bit-Debug\debug\CH_project_Qt_1.exe" (
    echo 方案2: 在Qt Creator中配置运行
    echo   1. 打开Qt Creator
    echo   2. 项目 ^(Ctrl+5^) -^> 运行
    echo   3. 设置可执行文件为：
    echo      build\Desktop_Qt_6_6_3_MinGW_64_bit-Debug\debug\CH_project_Qt_1.exe
    echo.
)

if not exist "build\Desktop_Qt_6_6_3_MinGW_64_bit-Debug\debug\CH_project_Qt_1.exe" (
    if not exist "release\CH_project_Qt_1.exe" (
        echo 方案3: 重新编译项目
        echo   1. 在Qt Creator中打开项目
        echo   2. 构建 -^> 运行qmake
        echo   3. 构建 -^> 构建项目 ^(Ctrl+B^)
        echo.
    )
)

echo ========================================
echo 按任意键退出...
pause >nul

