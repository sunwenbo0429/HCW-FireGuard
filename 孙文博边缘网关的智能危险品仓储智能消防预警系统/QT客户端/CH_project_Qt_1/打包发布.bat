@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

echo ========================================
echo   CH_project_Qt_1 打包发布工具
echo ========================================
echo.

:: 设置版本号
set "VERSION=1.0.0"
set "DATE_STAMP=%date:~0,4%%date:~5,2%%date:~8,2%"
set "RELEASE_NAME=CH_project_Qt_1_v%VERSION%_%DATE_STAMP%"
set "RELEASE_DIR=release"
set "ZIP_FILE=%RELEASE_NAME%.zip"

:: 检查 release 目录
if not exist "%RELEASE_DIR%" (
    echo [错误] release 目录不存在！
    echo 请先构建程序。
    pause
    exit /b 1
)

:: 检查主程序
if not exist "%RELEASE_DIR%\CH_project_Qt_1.exe" (
    echo [错误] 主程序不存在！
    echo 请先构建程序。
    pause
    exit /b 1
)

echo 版本: %VERSION%
echo 发布包名称: %RELEASE_NAME%
echo.
echo 准备打包以下内容:
echo - 主程序及所有依赖项
echo - 文档和说明文件
echo - 实用工具脚本
echo.

pause

echo.
echo 正在打包...
echo.

:: 检查是否安装了 7-Zip 或其他压缩工具
set "SEVEN_ZIP=C:\Program Files\7-Zip\7z.exe"
set "USE_POWERSHELL=0"

if exist "%SEVEN_ZIP%" (
    echo 使用 7-Zip 打包...
    "%SEVEN_ZIP%" a -tzip "%ZIP_FILE%" ".\%RELEASE_DIR%\*" -r
) else (
    echo 使用 PowerShell 打包...
    set "USE_POWERSHELL=1"
    powershell -Command "Compress-Archive -Path '.\%RELEASE_DIR%\*' -DestinationPath '.\%ZIP_FILE%' -Force"
)

if !errorlevel! equ 0 (
    echo.
    echo ========================================
    echo   打包成功！
    echo ========================================
    echo.
    echo 发布包: %ZIP_FILE%
    
    :: 显示文件大小
    for %%F in ("%ZIP_FILE%") do (
        set "SIZE=%%~zF"
        set /a SIZE_MB=!SIZE! / 1048576
        echo 文件大小: !SIZE_MB! MB
    )
    
    echo.
    echo 您可以将此 ZIP 文件分发给其他用户。
    echo.
) else (
    echo.
    echo [错误] 打包失败！
    echo.
)

pause

