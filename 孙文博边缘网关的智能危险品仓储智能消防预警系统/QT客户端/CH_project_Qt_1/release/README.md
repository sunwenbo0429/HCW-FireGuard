# CH_project_Qt_1 Release 部署说明

## 概述
这是一个基于 Qt 6 的温湿度监控和 MQTT 通信应用程序。

## 运行要求
- Windows 操作系统 (64位)
- 所有必需的 Qt 6 DLL 已经包含在当前目录中

## 已部署的依赖项
本 release 目录已经使用 `windeployqt` 工具部署了所有必需的依赖项：

### 核心 Qt 库
- Qt6Core.dll
- Qt6Gui.dll
- Qt6Widgets.dll
- Qt6Network.dll
- Qt6Mqtt.dll
- Qt6Svg.dll
- Qt6Pdf.dll

### 编译器运行时
- libgcc_s_seh-1.dll
- libstdc++-6.dll
- libwinpthread-1.dll

### DirectX 编译器
- D3Dcompiler_47.dll
- opengl32sw.dll

### Qt 插件
- **platforms/** - 平台插件（必需）
- **styles/** - 样式插件
- **iconengines/** - 图标引擎
- **imageformats/** - 图像格式支持
- **networkinformation/** - 网络信息
- **tls/** - TLS/SSL 支持
- **generic/** - 通用输入插件

### 翻译文件
- **translations/** - Qt 多语言翻译文件

## 运行方法

### 方法 1：双击运行
直接双击 `CH_project_Qt_1.exe` 即可运行

### 方法 2：命令行运行
```cmd
cd /d C:\Users\Administrator\Desktop\25051MCU\stm32_project\00stm32\QT\ban07\CH_project_Qt_1\release
CH_project_Qt_1.exe
```

或使用 PowerShell：
```powershell
cd C:\Users\Administrator\Desktop\25051MCU\stm32_project\00stm32\QT\ban07\CH_project_Qt_1\release
.\CH_project_Qt_1.exe
```

## 功能特性
1. 温湿度数据显示和监控
2. MQTT 客户端通信
3. 数据图表绘制（使用 QCustomPlot）
4. 多页面界面切换

## MQTT 配置
程序默认 MQTT 配置（可在界面中修改）：
- Broker: mqtt://broker.emqx.io
- Port: 1883
- Topics: 可在程序界面中设置

## 故障排除

### 如果程序无法启动
1. 确保所有 DLL 文件都在同一目录
2. 检查是否缺少 Visual C++ Redistributable
3. 查看是否有防火墙或杀毒软件阻止

### 如果 MQTT 连接失败
1. 检查网络连接
2. 确认 MQTT Broker 地址和端口
3. 检查防火墙设置

## 测试工具
目录中还包含 `mqtt_test.exe`，可用于测试 MQTT 连接功能。

## 更新日志
- 2025-10-19: 初始 release 版本部署
  - 部署所有 Qt 依赖项
  - 包含 MQTT 支持
  - 包含图表绘制功能

## 技术支持
如遇问题，请查看源代码目录中的文档或联系开发者。

