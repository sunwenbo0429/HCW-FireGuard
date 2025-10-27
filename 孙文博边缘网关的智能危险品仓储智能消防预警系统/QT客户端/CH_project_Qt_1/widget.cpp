#include "widget.h"
#include "ui_widget.h"
#include <QFile>
#include <QJsonObject>
#include <QJsonDocument>
#include <QDateTime>
#include <QTextCursor>
#include <QMessageBox>


Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
    , plotWindow(nullptr)
    , m_mqttClient(nullptr)
    , m_lastTemp(0.0)
    , m_lastHum(0.0)
    , m_lastTvoc(0.0)
    , m_alarmTimer(nullptr)
{
    ui->setupUi(this);
    QFile file(":/qrt/11.qss");
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QLatin1String(file.readAll());
        setStyleSheet(styleSheet);
        file.close();
    }
    w2=new widget2(this);
    stack=ui->stackedWidget;
    stack->addWidget(w2);

    w3=new widget3(this);
    stack=ui->stackedWidget;
    stack->addWidget(w3);

    /*默认状态*/
    stack->setCurrentIndex(2);//01
    // 设置按钮选中状态
    ui->pushButton_pic->setChecked(true);
    ui->pushButton_data->setChecked(false);
    
    // 注意：index=2是图形界面（PlotWindow），不需要启动w3
    // w3图表会在收到MQTT数据时自动启动

    // 加载图标
    QIcon icon(":/qrt/222.png");
    this->setWindowIcon(icon);
    this->setWindowTitle("智能消防预警系统");
    
    // 初始化MQTT功能
    m_mqttClient = new MqttClient(this);
    setupMqttUI();
    connectMqttSignals();
    
    // 将widget2的MQTT客户端设置为主窗口的MQTT客户端（共享连接）
    // 用户需要通过界面上的"连接"按钮手动连接MQTT服务器
    if (w2) {
        w2->setSharedMqttClient(m_mqttClient);
    }
    
    // 初始化警报系统
    m_alarmTimer = new QTimer(this);
    m_alarmTimer->setInterval(5000);  // 每5秒检查一次
    connect(m_alarmTimer, &QTimer::timeout, this, &Widget::checkAlarmTimeout);
    m_alarmTimer->start();
    
    // 初始化警报状态
    m_alarmActive["gas_leak"] = false;
    m_alarmActive["temperature"] = false;
    m_alarmActive["humidity"] = false;
    
    // 初始化警报弹窗状态
    m_alarmDialogShown["gas_leak"] = false;
    m_alarmDialogShown["temperature"] = false;
    m_alarmDialogShown["humidity"] = false;
    
    qDebug() << "警报系统已初始化，超时时间:" << ALARM_TIMEOUT_SECONDS << "秒";
}

Widget::~Widget()
{
    if (plotWindow) {
        delete plotWindow;
    }
    delete ui;
}


void Widget::on_pushButton_data_clicked()
{
    stack->setCurrentIndex(3);//02
    // 设置按钮选中状态
    ui->pushButton_data->setChecked(true);
    ui->pushButton_pic->setChecked(false);
    
    // 启动widget3中的图表功能
    if (w3) {
        w3->startChart();
    }
}

void Widget::on_pushButton_pic_clicked()
{
    stack->setCurrentIndex(2);//01
    // 设置按钮选中状态
    ui->pushButton_pic->setChecked(true);
    ui->pushButton_data->setChecked(false);
    
    // 注意：图形界面(index=2)显示PlotWindow，不是w3
    // w3图表在数据界面(index=3)中使用
}

void Widget::openPlotWindow()
{
    if (!plotWindow) {
        plotWindow = new PlotWindow();
    }
    plotWindow->show();
    plotWindow->raise();
    plotWindow->activateWindow();
}

void Widget::setupMqttUI()
{
    // 初始化UI控件状态（控件已在UI文件中创建）
    ui->pushButton_disconnect->setEnabled(false);
    ui->pushButton_send_test->setEnabled(false);
    ui->pushButton_send_message->setEnabled(false);
    ui->label_mqtt_status->setText("未连接");
    ui->label_mqtt_status->setStyleSheet("QLabel { color: red; font-weight: bold; }");
    
    // 设置MQTT消息显示区域的样式
    ui->textEdit_mqtt_messages->setStyleSheet(
        "QTextEdit {"
        "    background-color: #2b2b2b;"           // 深色背景
        "    color: #ffffff;"                      // 白色文字
        "    font-family: 'Consolas', 'Monaco', monospace;"  // 等宽字体
        "    font-size: 12px;"                     // 字体大小
        "    border: 2px solid #555555;"           // 边框
        "    border-radius: 8px;"                  // 圆角
        "    padding: 8px;"                        // 内边距
        "    selection-background-color: #4a90e2;" // 选中背景色
        "}"
        "QScrollBar:horizontal {"                  // 隐藏水平滚动条
        "    height: 0px;"
        "}"
    );
    
    // 设置不显示水平滚动条
    ui->textEdit_mqtt_messages->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->textEdit_mqtt_messages->setLineWrapMode(QTextEdit::WidgetWidth);  // 自动换行
}

void Widget::connectMqttSignals()
{
    if (!m_mqttClient) return;
    
    connect(m_mqttClient, &MqttClient::connected, this, &Widget::onMqttConnected);
    connect(m_mqttClient, &MqttClient::disconnected, this, &Widget::onMqttDisconnected);
    connect(m_mqttClient, &MqttClient::connectionError, this, &Widget::onMqttError);
    connect(m_mqttClient, &MqttClient::statusChanged, this, &Widget::onMqttStatusChanged);
    connect(m_mqttClient, &MqttClient::messageReceived, this, &Widget::onMqttMessageReceived);
    connect(m_mqttClient, &MqttClient::sensorDataReceived, this, &Widget::onSensorDataReceived);
    connect(m_mqttClient, &MqttClient::commandReceived, this, &Widget::onCommandReceived);
    
    // 连接警报信号
    connect(m_mqttClient, &MqttClient::alarmReceived, this, &Widget::onAlarmReceived);
    connect(m_mqttClient, &MqttClient::gasLeakAlarmReceived, this, &Widget::onGasLeakAlarm);
    connect(m_mqttClient, &MqttClient::temperatureAlarmReceived, this, &Widget::onTemperatureAlarm);
    connect(m_mqttClient, &MqttClient::humidityAlarmReceived, this, &Widget::onHumidityAlarm);
    connect(m_mqttClient, &MqttClient::smokeAlarmReceived, this, &Widget::onSmokeAlarm);
    
    qDebug() << "已连接所有MQTT信号（包括警报信号）";
}

void Widget::on_pushButton_connect_clicked()
{
    QString host = ui->lineEdit_server->text().trimmed();
    int port = ui->spinBox_port->value();
    QString username = ui->lineEdit_username->text().trimmed();
    QString password = ui->lineEdit_password->text();
    
    if (host.isEmpty()) {
        QMessageBox::warning(this, "错误", "请输入服务器地址");
        return;
    }
    
    m_mqttClient->setUsername(username);
    m_mqttClient->setPassword(password);
    m_mqttClient->connectToHost(host, port);
    
    ui->pushButton_connect->setEnabled(false);
    appendMqttMessage(QString("正在连接到 %1:%2...").arg(host).arg(port));
}

void Widget::on_pushButton_disconnect_clicked()
{
    m_mqttClient->disconnectFromHost();
    appendMqttMessage("正在断开连接...");
}

void Widget::onMqttConnected()
{
    ui->label_mqtt_status->setText("已连接");
    ui->label_mqtt_status->setStyleSheet("QLabel { color: green; font-weight: bold; }");
    ui->pushButton_connect->setEnabled(false);
    ui->pushButton_disconnect->setEnabled(true);
    ui->pushButton_send_test->setEnabled(true);
    ui->pushButton_send_message->setEnabled(true);
    
    appendMqttMessage("✓ MQTT连接成功！");
    QMessageBox::information(this, "连接成功", "MQTT连接成功！");
}

void Widget::onMqttDisconnected()
{
    ui->label_mqtt_status->setText("已断开");
    ui->label_mqtt_status->setStyleSheet("QLabel { color: red; font-weight: bold; }");
    ui->pushButton_connect->setEnabled(true);
    ui->pushButton_disconnect->setEnabled(false);
    ui->pushButton_send_test->setEnabled(false);
    ui->pushButton_send_message->setEnabled(false);
    
    appendMqttMessage("✗ MQTT连接已断开");
}

void Widget::onMqttError(const QString &error)
{
    ui->label_mqtt_status->setText(QString("错误: %1").arg(error));
    ui->label_mqtt_status->setStyleSheet("QLabel { color: red; font-weight: bold; }");
    ui->pushButton_connect->setEnabled(true);
    ui->pushButton_disconnect->setEnabled(false);
    ui->pushButton_send_test->setEnabled(false);
    ui->pushButton_send_message->setEnabled(false);
    
    appendMqttMessage(QString("❌ 错误: %1").arg(error));
    QMessageBox::critical(this, "MQTT错误", error);
}

void Widget::onMqttStatusChanged(const QString &status)
{
    ui->label_mqtt_status->setText(status);
    
    // 如果是订阅相关的消息，也显示到消息窗口
    if (status.contains("已订阅主题") || status.contains("订阅失败")) {
        QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
        QString displayText = QString("[%1] 📡 %2").arg(timestamp, status);
        appendMqttMessage(displayText);
    }
}

void Widget::onMqttMessageReceived(const QString &topic, const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    
    // 处理烟雾警报主题
    if (topic == "home/alarm/smoke") {
        qDebug() << "[Widget] 收到烟雾警报消息:" << message;
        
        // 解析JSON消息
        QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8());
        if (!doc.isNull() && doc.isObject()) {
            QJsonObject obj = doc.object();
            if (obj.contains("smoke")) {
                QString smokeStatus = obj["smoke"].toString();
                qDebug() << "[Widget] 烟雾状态:" << smokeStatus;
                
                // 在 widget2 的 listWidget_c21 中显示警报状态
                if (w2) {
                    if (smokeStatus == "detected") {
                        w2->showSmokeAlarmMessage(QString("[%1] 🚨 烟雾警报！检测到烟雾！")
                            .arg(timestamp));
                    } else if (smokeStatus == "clean") {
                        w2->showSmokeAlarmMessage(QString("[%1] ✓ 烟雾警报解除，恢复正常")
                            .arg(timestamp));
                    }
                }
            }
        }
        return;
    }
    
    // 获取当前界面索引
    int currentIndex = stack->currentIndex();
    bool isChartMode = (currentIndex == 2);  // 图形界面
    
    // 判断是否是传感器数据主题
    bool isSensorTopic = topic.contains("sensor") || topic == "home/sensor/data";
    
    // 如果是传感器数据主题且当前在图形模式，不显示（图形模式只显示折线图）
    if (isSensorTopic && isChartMode) {
        qDebug() << "[Widget::onMqttMessageReceived] 图形模式 - 跳过显示传感器主题消息（只显示折线图）:" << topic;
        return;
    }
    
    // 其他情况正常显示（数据界面显示传感器数据，图形界面显示控制消息）
    QString displayText = QString("[%1] 📥 主题: %2\n内容: %3").arg(timestamp, topic, message);
    appendMqttMessage(displayText);
}

void Widget::onSensorDataReceived(const QJsonObject &data)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    
    // 调试输出：显示接收到的JSON数据
    qDebug() << "[Widget] 收到传感器数据:" << data;
    
    // 获取当前显示模式 (2=图形界面, 3=数据界面)
    int currentIndex = stack->currentIndex();
    bool isChartMode = (currentIndex == 2);  // 图形界面
    
    qDebug() << "[Widget] 当前界面索引:" << currentIndex << (isChartMode ? "(图形模式)" : "(数据模式)");
    
    // 处理温湿度数据 {"temp":xx.xx,"hum":xx.xx}
    if (data.contains("temp") && data.contains("hum")) {
        m_lastTemp = data["temp"].toDouble();
        m_lastHum = data["hum"].toDouble();
        
        // 如果同一条消息中包含TVOC，也一起更新
        if (data.contains("TVOC")) {
            m_lastTvoc = data["TVOC"].toDouble();
        }
        
        qDebug() << "[Widget] 更新温湿度 - 温度:" << m_lastTemp << "湿度:" << m_lastHum << "TVOC:" << m_lastTvoc;
        
        // 更新PlotWindow中的折线图数据（仅图形模式）
        if (plotWindow && isChartMode) {
            plotWindow->updateSensorData(m_lastTemp, m_lastHum, m_lastTvoc);
            qDebug() << "[Widget] 已更新PlotWindow数据";
        }
        
        // 同时更新widget3的图表（无论哪个界面都更新）
        if (w3) {
            // 使用TVOC原始数据（不缩放，和温度湿度一样）
                w3->updateSensorData(m_lastTemp, m_lastHum, m_lastTvoc);
                qDebug() << "[Widget] 已更新widget3图表数据（TVOC:" << m_lastTvoc << "mg/m³）";
        }
        
        // 只在图形模式时显示到textEdit_mqtt_messages
        if (isChartMode) {
            QString info = QString("[%1] 📊 传感器数据: 温度: %2°C, 湿度: %3%, TVOC: %4")
                           .arg(timestamp).arg(m_lastTemp, 0, 'f', 1).arg(m_lastHum, 0, 'f', 1).arg(m_lastTvoc, 0, 'f', 3);
            appendMqttMessage(info);
            qDebug() << "[Widget] 图形模式 - 温湿度数据已显示";
        }
    }
    // 处理独立的TVOC数据 {"TVOC":xx.xx,"CO2":xx,"CH2O":xx.xx}
    else if (data.contains("TVOC")) {
        m_lastTvoc = data["TVOC"].toDouble();
        
        qDebug() << "[Widget] 更新TVOC数据:" << m_lastTvoc;
        
        // 使用缓存的温湿度值，更新PlotWindow（仅图形模式）
        if (plotWindow && isChartMode) {
            plotWindow->updateSensorData(m_lastTemp, m_lastHum, m_lastTvoc);
            qDebug() << "[Widget] 已更新PlotWindow（使用缓存温湿度:" << m_lastTemp << m_lastHum << "）";
        }
        
        // 同时更新widget3的图表（使用缓存的温湿度值和TVOC原始值）
        if (w3) {
            w3->updateSensorData(m_lastTemp, m_lastHum, m_lastTvoc);
            qDebug() << "[Widget] 已更新widget3图表数据（使用缓存温湿度，TVOC:" << m_lastTvoc << "mg/m³）";
        }
        
        // 只在图形模式时显示到textEdit_mqtt_messages
        if (isChartMode) {
            QString info = QString("[%1] 📊 TVOC更新: %2 ppm")
                           .arg(timestamp).arg(m_lastTvoc, 0, 'f', 3);
            appendMqttMessage(info);
            qDebug() << "[Widget] 图形模式 - TVOC数据已显示";
        }
    }
    // 兼容旧格式的数据 {"temperature":xx,"humidity":xx,"smoke":xx}
    else if (w3 && data.contains("temperature") && data.contains("humidity") && data.contains("smoke")) {
        double temp = data["temperature"].toDouble();
        double humidity = data["humidity"].toDouble();
        double smoke = data["smoke"].toDouble();
        
        // 调用widget3的方法来更新图表数据（无论哪个界面都更新）
        w3->updateSensorData(temp, humidity, smoke);
        qDebug() << "[Widget] 已更新widget3图表数据（旧格式）";
        
        // 只在图形模式时显示到textEdit_mqtt_messages
        if (isChartMode) {
            QString info = QString("[%1] 📊 传感器数据: 温度: %.1f°C, 湿度: %.1f%%, 烟雾: %.1f")
                           .arg(timestamp).arg(temp, humidity, smoke);
            appendMqttMessage(info);
            qDebug() << "[Widget] 图形模式 - 传感器数据已显示到textEdit_mqtt_messages";
        } else {
            qDebug() << "[Widget] 数据模式 - 传感器数据不显示到textEdit_mqtt_messages";
        }
    }
    else {
        // 如果数据格式不匹配，显示调试信息（不管哪个模式都显示）
        qDebug() << "[Widget] 未识别的数据格式，JSON keys:" << data.keys();
        appendMqttMessage(QString("[%1] ⚠️ 收到未识别格式的传感器数据").arg(timestamp));
    }
}

void Widget::onCommandReceived(const QString &command)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString displayText = QString("[%1] 🎛️ 收到命令: %2").arg(timestamp, command);
    appendMqttMessage(displayText);
    
    // 这里可以根据命令执行相应的操作
    if (command.contains("alarm")) {
        // 触发报警
        appendMqttMessage(QString("[%1] 🚨 触发报警！").arg(timestamp));
        QMessageBox::warning(this, "报警", "收到报警命令！");
    }
}

void Widget::on_pushButton_send_test_clicked()
{
    if (!m_mqttClient || !m_mqttClient->isConnected()) {
        QMessageBox::warning(this, "错误", "MQTT未连接");
        return;
    }
    
    // 生成随机测试数据
    static int counter = 0;
    counter++;
    
    double temperature = 20.0 + (counter % 20) + (rand() % 100) / 100.0;
    double humidity = 40.0 + (counter % 30) + (rand() % 100) / 100.0;
    double smoke = (counter % 10) + (rand() % 100) / 100.0;
    double gas = (counter % 15) + (rand() % 100) / 100.0;
    
    // 发送传感器数据
    m_mqttClient->sendSensorData(temperature, humidity, smoke, gas);
    
    // 更新显示
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString info = QString("[%1] 📤 发送测试数据 #%2: 温度: %.1f°C, 湿度: %.1f%%, 烟雾: %.1f, 气体: %.1f")
                   .arg(timestamp).arg(counter).arg(temperature, humidity, smoke, gas);
    appendMqttMessage(info);
    
    // 同时更新图表（如果在数据页面）
    if (w3) {
        w3->updateSensorData(temperature, humidity, smoke);
    }
}

void Widget::appendMqttMessage(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString formattedMessage;
    
    // 如果消息已经包含时间戳，直接使用
    if (message.startsWith("[")) {
        formattedMessage = message;
    } else {
        formattedMessage = QString("[%1] %2").arg(timestamp, message);
    }
    
    // 根据消息类型设置不同颜色
    QString coloredMessage;
    if (formattedMessage.contains("✓") || formattedMessage.contains("连接成功")) {
        // 成功消息 - 绿色
        coloredMessage = QString("<span style='color: #4CAF50; font-weight: bold;'>%1</span>").arg(formattedMessage);
    } else if (formattedMessage.contains("✗") || formattedMessage.contains("❌") || formattedMessage.contains("错误")) {
        // 错误消息 - 红色
        coloredMessage = QString("<span style='color: #F44336; font-weight: bold;'>%1</span>").arg(formattedMessage);
    } else if (formattedMessage.contains("📥")) {
        // 接收消息 - 蓝色
        coloredMessage = QString("<span style='color: #2196F3;'>%1</span>").arg(formattedMessage);
    } else if (formattedMessage.contains("📤")) {
        // 发送消息 - 橙色
        coloredMessage = QString("<span style='color: #FF9800;'>%1</span>").arg(formattedMessage);
    } else if (formattedMessage.contains("📊")) {
        // 传感器数据 - 青色
        coloredMessage = QString("<span style='color: #00BCD4;'>%1</span>").arg(formattedMessage);
    } else if (formattedMessage.contains("🚨") || formattedMessage.contains("🎛️")) {
        // 报警和命令 - 黄色
        coloredMessage = QString("<span style='color: #FFEB3B; font-weight: bold;'>%1</span>").arg(formattedMessage);
    } else {
        // 普通消息 - 白色
        coloredMessage = QString("<span style='color: #FFFFFF;'>%1</span>").arg(formattedMessage);
    }
    
    ui->textEdit_mqtt_messages->append(coloredMessage);
    
    // 自动滚动到底部
    QTextCursor cursor = ui->textEdit_mqtt_messages->textCursor();
    cursor.movePosition(QTextCursor::End);
    ui->textEdit_mqtt_messages->setTextCursor(cursor);
}

void Widget::on_pushButton_send_message_clicked()
{
    if (!m_mqttClient || !m_mqttClient->isConnected()) {
        QMessageBox::warning(this, "错误", "MQTT未连接");
        return;
    }
    
    QString topic = ui->lineEdit_send_topic->text().trimmed();
    QString message = ui->lineEdit_send_message->text().trimmed();
    
    if (topic.isEmpty()) {
        QMessageBox::warning(this, "错误", "请输入主题");
        ui->lineEdit_send_topic->setFocus();
        return;
    }
    
    if (message.isEmpty()) {
        QMessageBox::warning(this, "错误", "请输入消息内容");
        ui->lineEdit_send_message->setFocus();
        return;
    }
    
    // 发送消息
    m_mqttClient->publish(topic, message);
    
    // 显示发送的消息
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString info = QString("[%1] 📤 发送到主题 '%2': %3").arg(timestamp, topic, message);
    appendMqttMessage(info);
    
    // 清空输入框
    ui->lineEdit_send_message->clear();
    ui->lineEdit_send_message->setFocus();
}

// ==================== 警报处理方法 ====================

void Widget::onAlarmReceived(const QString &alarmType, const QJsonObject &alarmData)
{
    qDebug() << "[Widget] 收到警报 -" << alarmType << ":" << alarmData;
    
    // 更新最后接收时间
    m_alarmLastReceived[alarmType] = QDateTime::currentDateTime();
    m_alarmActive[alarmType] = true;
    
    // 提取警报信息
    QString message = alarmData.value("message").toString("警报触发");
    int level = alarmData.value("level").toInt(1);
    
    // 显示到MQTT消息框
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString displayText = QString("[%1] 🚨 %2警报: %3 (级别:%4)")
                          .arg(timestamp)
                          .arg(getAlarmTypeName(alarmType))
                          .arg(message)
                          .arg(level);
    appendMqttMessage(displayText);
    
    // 更新警报显示框
    updateAlarmDisplay(alarmType, message, true);
}

void Widget::onGasLeakAlarm(const QJsonObject &data)
{
    QString message = data.value("message").toString("检测到气体泄漏！");
    int level = data.value("level").toInt(1);
    double value = data.value("value").toDouble(0.0);
    
    QString fullMessage = message;
    if (value > 0) {
        fullMessage += QString(" 当前浓度: %1 ppm").arg(value, 0, 'f', 1);
    }
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    
    // 只在首次收到警报时弹出对话框
    if (!m_alarmDialogShown["gas_leak"]) {
        m_alarmDialogShown["gas_leak"] = true;  // 先设置标志，防止重复弹窗
        qDebug() << "[Widget] 气体泄漏警报 - 首次弹窗";
        showAlarmDialog("🚨 气体泄漏警报", fullMessage, level, "gas_leak");
    } else {
        qDebug() << "[Widget] 气体泄漏警报 - 已弹过窗，跳过";
    }
    
    // 显示到widget2的listWidget_c21
    if (w2) {
        QString displayMsg = QString("[%1] 🚨 气体泄漏警报！%2").arg(timestamp, fullMessage);
        w2->showGasAlarmMessage(displayMsg);
        qDebug() << "[Widget] 气体警报已显示到listWidget_c21";
    }
    
    qDebug() << "[Widget] 气体泄漏警报已处理";
}

void Widget::onTemperatureAlarm(const QJsonObject &data)
{
    QString message = data.value("message").toString("温度异常！");
    int level = data.value("level").toInt(1);
    double value = data.value("value").toDouble(0.0);
    
    QString fullMessage = message;
    if (value > 0) {
        fullMessage += QString(" 当前温度: %1°C").arg(value, 0, 'f', 1);
    }
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    
    // 只在首次收到警报时弹出对话框
    if (!m_alarmDialogShown["temperature"]) {
        m_alarmDialogShown["temperature"] = true;  // 先设置标志，防止重复弹窗
        qDebug() << "[Widget] 温度警报 - 首次弹窗";
        showAlarmDialog("🌡️ 温度报警", fullMessage, level, "temperature");
    } else {
        qDebug() << "[Widget] 温度警报 - 已弹过窗，跳过";
    }
    
    // 显示到widget2的listWidget_c23
    if (w2) {
        QString displayMsg = QString("[%1] 🌡️ 温度警报！%2").arg(timestamp, fullMessage);
        w2->showTemperatureAlarmMessage(displayMsg);
        qDebug() << "[Widget] 温度警报已显示到listWidget_c23";
    }
    
    qDebug() << "[Widget] 温度警报已处理";
}

void Widget::onHumidityAlarm(const QJsonObject &data)
{
    QString message = data.value("message").toString("湿度异常！");
    int level = data.value("level").toInt(1);
    double value = data.value("value").toDouble(0.0);
    
    QString fullMessage = message;
    if (value > 0) {
        fullMessage += QString(" 当前湿度: %1%").arg(value, 0, 'f', 1);
    }
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    
    // 只在首次收到警报时弹出对话框
    if (!m_alarmDialogShown["humidity"]) {
        m_alarmDialogShown["humidity"] = true;  // 先设置标志，防止重复弹窗
        qDebug() << "[Widget] 湿度警报 - 首次弹窗";
        showAlarmDialog("💧 湿度报警", fullMessage, level, "humidity");
    } else {
        qDebug() << "[Widget] 湿度警报 - 已弹过窗，跳过";
    }
    
    // 显示到widget2的listWidget_c22
    if (w2) {
        QString displayMsg = QString("[%1] 💧 湿度警报！%2").arg(timestamp, fullMessage);
        w2->showHumidityAlarmMessage(displayMsg);
        qDebug() << "[Widget] 湿度警报已显示到listWidget_c22";
    }
    
    qDebug() << "[Widget] 湿度警报已处理";
}

void Widget::onSmokeAlarm(const QJsonObject &data)
{
    QString message = data.value("message").toString("检测到烟雾！");
    int level = data.value("level").toInt(3);  // 烟雾警报默认为最高级别
    QString smokeStatus = data.value("smoke").toString("");
    double value = data.value("value").toDouble(0.0);
    
    QString fullMessage = message;
    if (value > 0) {
        fullMessage += QString(" 当前TVOC浓度: %1 mg/m³").arg(value, 0, 'f', 1);
    }
    
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    
    // 只在首次收到警报时弹出对话框
    if (!m_alarmDialogShown["smoke"]) {
        m_alarmDialogShown["smoke"] = true;  // 先设置标志，防止重复弹窗
        qDebug() << "[Widget] 烟雾警报 - 首次弹窗";
        showAlarmDialog("🚨 烟雾警报", fullMessage, level, "smoke");
    } else {
        qDebug() << "[Widget] 烟雾警报 - 已弹过窗，跳过";
    }
    
    // 显示到widget2的listWidget_c21（保持与原有的烟雾警报显示位置一致）
    if (w2) {
        QString displayMsg = QString("[%1] 🚨 烟雾警报！%2").arg(timestamp, fullMessage);
        w2->showSmokeAlarmMessage(displayMsg);
        qDebug() << "[Widget] 烟雾警报已显示到listWidget_c21";
    }
    
    qDebug() << "[Widget] 烟雾警报已处理";
}

void Widget::showAlarmDialog(const QString &title, const QString &message, int level, const QString &alarmType)
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle(title);
    msgBox.setText(message);
    
    // 根据级别设置图标
    switch (level) {
    case 1:
        msgBox.setIcon(QMessageBox::Warning);
        break;
    case 2:
        msgBox.setIcon(QMessageBox::Critical);
        break;
    case 3:
        msgBox.setIcon(QMessageBox::Critical);
        msgBox.setStandardButtons(QMessageBox::Ok);
        // 可以添加声音提示
        QApplication::beep();
        break;
    default:
        msgBox.setIcon(QMessageBox::Information);
    }
    
    // 显示对话框（阻塞式）
    msgBox.exec();
    
    // 用户点击确定后，重置弹窗标志，允许下次警报再次弹窗
    m_alarmDialogShown[alarmType] = false;
    qDebug() << "[Widget] 用户关闭警报对话框，已重置弹窗标志:" << alarmType;
}

void Widget::updateAlarmDisplay(const QString &alarmType, const QString &message, bool isActive)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    QString statusIcon = isActive ? "🔴" : "🟢";
    QString displayText = QString("[%1] %2 %3: %4")
                          .arg(timestamp)
                          .arg(statusIcon)
                          .arg(getAlarmTypeName(alarmType))
                          .arg(message);
    
    // 显示到MQTT消息框（警报显示框）
    appendMqttMessage(displayText);
}

void Widget::clearAlarmDisplay(const QString &alarmType)
{
    updateAlarmDisplay(alarmType, "警报已自动解除", false);
    m_alarmActive[alarmType] = false;
    
    // 重置弹窗标志，下次警报时可以再次弹窗
    m_alarmDialogShown[alarmType] = false;
    qDebug() << "[Widget] 警报已解除，重置弹窗标志:" << alarmType;
}

void Widget::checkAlarmTimeout()
{
    QDateTime now = QDateTime::currentDateTime();
    
    // 检查每个警报是否超时
    QStringList alarmTypes = {"gas_leak", "temperature", "humidity", "smoke"};
    
    for (const QString &alarmType : alarmTypes) {
        // 如果警报当前是激活状态
        if (m_alarmActive.value(alarmType, false)) {
            // 检查是否有最后接收时间
            if (m_alarmLastReceived.contains(alarmType)) {
                QDateTime lastReceived = m_alarmLastReceived[alarmType];
                qint64 secondsSinceLastAlarm = lastReceived.secsTo(now);
                
                // 如果超过超时时间，自动解除警报
                if (secondsSinceLastAlarm >= ALARM_TIMEOUT_SECONDS) {
                    qDebug() << "[Widget] 警报超时自动解除:" << alarmType 
                             << "最后接收:" << secondsSinceLastAlarm << "秒前";
                    clearAlarmDisplay(alarmType);
                }
            }
        }
    }
}

QString Widget::getAlarmTypeName(const QString &alarmType)
{
    if (alarmType == "gas_leak") return "气体泄漏";
    if (alarmType == "temperature") return "温度";
    if (alarmType == "humidity") return "湿度";
    if (alarmType == "smoke") return "烟雾";
    return alarmType;
}

