QT += core widgets mqtt network

CONFIG += c++17

TARGET = mqtt_test
TEMPLATE = app

SOURCES += mqtt_test.cpp

# 确保包含必要的模块
QT += core widgets mqtt network

# Windows特定配置
win32 {
    CONFIG += console
}
