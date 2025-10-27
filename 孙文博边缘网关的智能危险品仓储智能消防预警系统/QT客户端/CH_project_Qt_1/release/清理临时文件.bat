@echo off
chcp 65001 >nul
echo ========================================
echo   清理临时文件和日志
echo ========================================
echo.
echo 此脚本将清理程序运行产生的临时文件和日志
echo.
echo 警告：此操作不可恢复！
echo.
pause

set "CLEANED=0"

echo.
echo 正在清理...

:: 清理日志文件
if exist "*.log" (
    del /q "*.log" 2>nul
    if !errorlevel! equ 0 (
        echo [已清理] 日志文件 (*.log)
        set /a CLEANED+=1
    )
)

:: 清理临时文件
if exist "*.tmp" (
    del /q "*.tmp" 2>nul
    if !errorlevel! equ 0 (
        echo [已清理] 临时文件 (*.tmp)
        set /a CLEANED+=1
    )
)

:: 清理备份文件
if exist "*.bak" (
    del /q "*.bak" 2>nul
    if !errorlevel! equ 0 (
        echo [已清理] 备份文件 (*.bak)
        set /a CLEANED+=1
    )
)

echo.
echo ========================================
echo 清理完成
echo ========================================
echo.

if %CLEANED% equ 0 (
    echo 没有找到需要清理的文件。
) else (
    echo 已清理 %CLEANED% 类文件。
)

echo.
pause

