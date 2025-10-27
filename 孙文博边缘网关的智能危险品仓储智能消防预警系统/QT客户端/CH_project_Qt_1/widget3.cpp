#include "widget3.h"
#include "ui_widget3.h"
#include <QPainter>
#include <QRandomGenerator>
#include <QDateTime>
#include <QTimer>
#include <QtMath>
#include <QColorDialog>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>

widget3::widget3(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::widget3),
    m_customPlot(nullptr),
    m_dataTimer(new QTimer(this)),
    m_currentTime(0.0),
    m_maxDataPoints(100),
    m_isRunning(false),
    m_line1Offset(50.0),
    m_line2Offset(30.0),
    m_line3Offset(70.0),
    m_line1Amplitude(20.0),
    m_line2Amplitude(15.0),
    m_line3Amplitude(25.0),
    m_line1Frequency(0.5),
    m_line2Frequency(0.8),
    m_line3Frequency(0.3),
    m_mqttDataMode(false),
    m_lastTemperature(25.0),
    m_lastHumidity(50.0),
    m_lastSmoke(0.0)
{
    ui->setupUi(this);
    initChart();
    setupChartButtons();
    
    // 连接定时器
    connect(m_dataTimer, &QTimer::timeout, this, &widget3::updateChartData);
    
    // 设置默认更新间隔
    m_dataTimer->setInterval(100); // 100ms
    
    // 连接控制面板信号
    setupControlPanel();
}

widget3::~widget3()
{
    if (m_dataTimer->isActive()) {
        m_dataTimer->stop();
    }
    delete ui;
}

void widget3::initChart()
{
    // 创建QCustomPlot实例
    m_customPlot = new QCustomPlot(this);
    
    // 设置图表到label_tu01的位置
    if (ui->label_tu01) {
        // 获取label_tu01的父部件
        QWidget *parentWidget = ui->label_tu01->parentWidget();
        if (parentWidget) {
            // 隐藏原始label
            ui->label_tu01->setVisible(false);
            
            // 如果label_tu01位于布局中，直接替换widget
            QLayout *parentLayout = ui->label_tu01->parentWidget()->layout();
            if (parentLayout) {
                // 移除原始label
                parentLayout->removeWidget(ui->label_tu01);
                // 直接添加图表视图到布局中
                parentLayout->addWidget(m_customPlot);
            } else {
                // 如果没有布局，直接设置父部件和几何信息
                QPoint globalPos = ui->label_tu01->mapToGlobal(QPoint(0, 0));
                QPoint localPos = parentWidget->mapFromGlobal(globalPos);
                m_customPlot->setParent(parentWidget);
                m_customPlot->setGeometry(QRect(localPos, ui->label_tu01->size()));
            }
            
            // 设置图表视图的大小策略
            m_customPlot->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        }
    }
    
    setupPlot();
    setupChartButtons();
}

void widget3::setupPlot()
{
    // 设置交互方式
    m_customPlot->setInteractions(QCustomPlot::iRangeDrag | QCustomPlot::iRangeZoom);
    
    // 添加三条折线
    QCPGraph *graph1 = m_customPlot->addGraph();
    QCPGraph *graph2 = m_customPlot->addGraph();
    QCPGraph *graph3 = m_customPlot->addGraph();
    
    // 设置线条属性
    graph1->setPen(QPen(Qt::red, 2));
    graph1->setName("温度传感器 (°C)");
    
    graph2->setPen(QPen(Qt::green, 2));
    graph2->setName("湿度传感器 (%)");
    
    graph3->setPen(QPen(Qt::blue, 2));
    graph3->setName("TVOC (mg/m³)");
    
    // 设置坐标轴标签（包含时间和单位）
    m_customPlot->xAxis->setLabel("时间 (秒)");
    m_customPlot->yAxis->setLabel("数值 (°C/% /mg/m³)");
    
    // 设置坐标轴范围
    m_customPlot->xAxis->setRange(0, 10);
    m_customPlot->yAxis->setRange(0, 100);  // Y轴范围：温度0-50°C，湿度0-100%，TVOC 0-5 mg/m³
    
    // 显示图例（简化版本）
    m_customPlot->legend->setVisible(true);
    m_customPlot->legend->setFont(QFont("Arial", 9));
    
    // 设置背景色为#182442
    m_customPlot->setBackground(QColor(0x18, 0x24, 0x42));
}

void widget3::startChart()
{
    if (!m_isRunning) {
        m_isRunning = true;
        m_dataTimer->start();
    }
}

void widget3::stopChart()
{
    if (m_isRunning) {
        m_isRunning = false;
        m_dataTimer->stop();
    }
}

void widget3::resetChart()
{
    stopChart();
    clearAllData();
    m_currentTime = 0.0;
    
    // 重置坐标轴范围
    m_customPlot->xAxis->setRange(0, 10);
    m_customPlot->yAxis->setRange(0, 100);
    m_customPlot->replot();
}

void widget3::updateChartData()
{
    // 不再生成模拟数据，只等待真实的MQTT数据通过updateSensorData()传入
    // generateRandomData(); // 已删除模拟数据生成
    
    // 自动调整X轴范围以显示最新数据
    if (m_currentTime > 10) {
        m_customPlot->xAxis->setRange(m_currentTime - 10, m_currentTime);
    }
    
    m_customPlot->replot();
}

void widget3::updateData(int lineIndex, double x, double y)
{
    if (lineIndex >= 0 && lineIndex < m_customPlot->graphCount()) {
        m_customPlot->graph(lineIndex)->addData(x, y);
        
        // 限制数据点数量以避免内存问题
        if (m_customPlot->graph(lineIndex)->dataCount() > m_maxDataPoints) {
            m_customPlot->graph(lineIndex)->clearData();
        }
    }
}

void widget3::updateAllData(double x, double y1, double y2, double y3)
{
    updateData(0, x, y1);
    updateData(1, x, y2);
    updateData(2, x, y3);
}

void widget3::clearAllData()
{
    for (int i = 0; i < m_customPlot->graphCount(); ++i) {
        m_customPlot->graph(i)->clearData();
    }
}

void widget3::generateRandomData()
{
    m_currentTime += 0.1; // 每次增加0.1秒
    
    // 生成三条不同的模拟数据
    // 第一条线：温度传感器数据（带正弦波动）- 范围：15-35°C
    double temp = 25.0 + 8.0 * qSin(m_line1Frequency * m_currentTime) + 
                  (QRandomGenerator::global()->bounded(4) - 2); // 添加随机噪声
    
    // 第二条线：湿度传感器数据（带余弦波动）- 范围：30-80%
    double humidity = 55.0 + 20.0 * qCos(m_line2Frequency * m_currentTime) + 
                      (QRandomGenerator::global()->bounded(6) - 3);
    
    // 第三条线：TVOC数据（×100后）- 范围：0-500 (实际0-5 ppm)
    double concentration = 800.0 + 400.0 * qSin(m_line3Frequency * m_currentTime * 2) * 
                          qCos(m_line3Frequency * m_currentTime) + 
                          (QRandomGenerator::global()->bounded(100) - 50);
    
    // 确保数值在合理范围内
    temp = qBound(10.0, temp, 40.0);           // 温度范围：10-40°C
    humidity = qBound(20.0, humidity, 90.0);   // 湿度范围：20-90%
    concentration = qBound(400.0, concentration, 3000.0);  // 浓度范围：400-3000 mg/m³
    
    // 更新数据
    updateAllData(m_currentTime, temp, humidity, concentration);
    
    // 限制每条线的数据点数量
    for (int i = 0; i < m_customPlot->graphCount(); ++i) {
        QCPGraph *graph = m_customPlot->graph(i);
        if (graph->dataCount() > m_maxDataPoints) {
            if (graph->dataCount() > m_maxDataPoints * 1.2) {
                graph->clearData();
            }
        }
    }
}

void widget3::setupControlPanel()
{
    // 连接颜色选择按钮
    connect(ui->pushButton_color1, &QPushButton::clicked, this, [this]() {
        QColor color = QColorDialog::getColor(Qt::red, this, "选择温度传感器颜色");
        if (color.isValid() && m_customPlot->graphCount() > 0) {
            QPen pen = m_customPlot->graph(0)->pen();
            pen.setColor(color);
            m_customPlot->graph(0)->setPen(pen);
            m_customPlot->replot();
            
            // 更新按钮颜色显示
            QString styleSheet = QString("QPushButton { background-color: %1; }").arg(color.name());
            ui->pushButton_color1->setStyleSheet(styleSheet);
        }
    });
    
    connect(ui->pushButton_color2, &QPushButton::clicked, this, [this]() {
        QColor color = QColorDialog::getColor(Qt::green, this, "选择湿度传感器颜色");
        if (color.isValid() && m_customPlot->graphCount() > 1) {
            QPen pen = m_customPlot->graph(1)->pen();
            pen.setColor(color);
            m_customPlot->graph(1)->setPen(pen);
            m_customPlot->replot();
            
            // 更新按钮颜色显示
            QString styleSheet = QString("QPushButton { background-color: %1; }").arg(color.name());
            ui->pushButton_color2->setStyleSheet(styleSheet);
        }
    });
    
    connect(ui->pushButton_color3, &QPushButton::clicked, this, [this]() {
        QColor color = QColorDialog::getColor(Qt::blue, this, "选择三合一传感器颜色");
        if (color.isValid() && m_customPlot->graphCount() > 2) {
            QPen pen = m_customPlot->graph(2)->pen();
            pen.setColor(color);
            m_customPlot->graph(2)->setPen(pen);
            m_customPlot->replot();
            
            // 更新按钮颜色显示
            QString styleSheet = QString("QPushButton { background-color: %1; }").arg(color.name());
            ui->pushButton_color3->setStyleSheet(styleSheet);
        }
    });
    
    // 连接线条样式下拉框
    connect(ui->comboBox_style1, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int index) {
        if (m_customPlot->graphCount() > 0) {
            QPen pen = m_customPlot->graph(0)->pen();
            pen.setStyle(getLineStyle(index));
            m_customPlot->graph(0)->setPen(pen);
            m_customPlot->replot();
        }
    });
    
    connect(ui->comboBox_style2, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int index) {
        if (m_customPlot->graphCount() > 1) {
            QPen pen = m_customPlot->graph(1)->pen();
            pen.setStyle(getLineStyle(index));
            m_customPlot->graph(1)->setPen(pen);
            m_customPlot->replot();
        }
    });
    
    connect(ui->comboBox_style3, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int index) {
        if (m_customPlot->graphCount() > 2) {
            QPen pen = m_customPlot->graph(2)->pen();
            pen.setStyle(getLineStyle(index));
            m_customPlot->graph(2)->setPen(pen);
            m_customPlot->replot();
        }
    });
    
    // 连接线条宽度调节器
    connect(ui->spinBox_width1, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        if (m_customPlot->graphCount() > 0) {
            QPen pen = m_customPlot->graph(0)->pen();
            pen.setWidth(value);
            m_customPlot->graph(0)->setPen(pen);
            m_customPlot->replot();
        }
    });
    
    connect(ui->spinBox_width2, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        if (m_customPlot->graphCount() > 1) {
            QPen pen = m_customPlot->graph(1)->pen();
            pen.setWidth(value);
            m_customPlot->graph(1)->setPen(pen);
            m_customPlot->replot();
        }
    });
    
    connect(ui->spinBox_width3, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int value) {
        if (m_customPlot->graphCount() > 2) {
            QPen pen = m_customPlot->graph(2)->pen();
            pen.setWidth(value);
            m_customPlot->graph(2)->setPen(pen);
            m_customPlot->replot();
        }
    });
    
    // 初始化按钮颜色显示
    ui->pushButton_color1->setStyleSheet("QPushButton { background-color: red; }");
    ui->pushButton_color2->setStyleSheet("QPushButton { background-color: green; }");
    ui->pushButton_color3->setStyleSheet("QPushButton { background-color: blue; }");
}

Qt::PenStyle widget3::getLineStyle(int index)
{
    switch (index) {
        case 0: return Qt::SolidLine;      // 实线
        case 1: return Qt::DashLine;       // 虚线
        case 2: return Qt::DotLine;        // 点线
        case 3: return Qt::DashDotLine;    // 点划线
        default: return Qt::SolidLine;
    }
}

void widget3::setupChartButtons()
{
    // 使用UI文件中的按钮
    m_startButton = ui->pushButton_start;
    m_stopButton = ui->pushButton_stop;
    m_resetButton = ui->pushButton_reset;
    m_intervalSpinBox = ui->spinBox_interval;
    m_statusLabel = ui->label_status;
    
    // 设置按钮样式
    m_startButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-weight: bold; padding: 6px 12px; border-radius: 4px; }");
    m_stopButton->setStyleSheet("QPushButton { background-color: #f44336; color: white; font-weight: bold; padding: 6px 12px; border-radius: 4px; }");
    m_resetButton->setStyleSheet("QPushButton { background-color: #2196F3; color: white; font-weight: bold; padding: 6px 12px; border-radius: 4px; }");
    
    // 设置标签样式
    ui->label_interval->setStyleSheet("QLabel { color: white; font-weight: bold; }");
    m_statusLabel->setStyleSheet("QLabel { color: white; font-weight: bold; background-color: rgba(24, 36, 66, 150); padding: 4px; border-radius: 3px; }");
    
    // 设置间隔输入框样式
    m_intervalSpinBox->setStyleSheet("QSpinBox { background-color: white; padding: 2px; border-radius: 2px; }");
    
    // 连接信号槽
    connect(m_startButton, &QPushButton::clicked, this, &widget3::onStartButtonClicked);
    connect(m_stopButton, &QPushButton::clicked, this, &widget3::onStopButtonClicked);
    connect(m_resetButton, &QPushButton::clicked, this, &widget3::onResetButtonClicked);
    connect(m_intervalSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &widget3::onIntervalChanged);
    
    // 初始状态设置
    m_stopButton->setEnabled(false);
}

void widget3::onStartButtonClicked()
{
    if (!m_isRunning) {
        m_isRunning = true;
        m_dataTimer->start();
        m_statusLabel->setText("状态: 运行中");
        m_statusLabel->setStyleSheet("QLabel { color: white; font-weight: bold; background-color: rgba(76, 175, 80, 150); padding: 4px; border-radius: 3px; }");
        m_startButton->setEnabled(false);
        m_stopButton->setEnabled(true);
    }
}

void widget3::onStopButtonClicked()
{
    if (m_isRunning) {
        m_isRunning = false;
        m_dataTimer->stop();
        m_statusLabel->setText("状态: 已停止");
        m_statusLabel->setStyleSheet("QLabel { color: white; font-weight: bold; background-color: rgba(24, 36, 66, 150); padding: 4px; border-radius: 3px; }");
        m_startButton->setEnabled(true);
        m_stopButton->setEnabled(false);
    }
}

void widget3::onResetButtonClicked()
{
    onStopButtonClicked();
    clearAllData();
    m_currentTime = 0.0;
    
    // 重置坐标轴范围
    m_customPlot->xAxis->setRange(0, 10);
    m_customPlot->yAxis->setRange(0, 100);
    m_customPlot->replot();
    
    m_statusLabel->setText("状态: 已重置");
    m_statusLabel->setStyleSheet("QLabel { color: white; font-weight: bold; background-color: rgba(33, 150, 243, 150); padding: 4px; border-radius: 3px; }");
}

void widget3::updateSensorData(double temperature, double humidity, double smoke)
{
    m_lastTemperature = temperature;
    m_lastHumidity = humidity;
    m_lastSmoke = smoke;
    m_mqttDataMode = true;
    
    // 如果图表未运行，自动启动
    if (!m_isRunning) {
        qDebug() << "[widget3] 收到数据时图表未运行，自动启动图表";
        startChart();
    }
    
    // 更新图表数据
    updateAllData(m_currentTime, temperature, humidity, smoke);
    m_currentTime += 0.1; // 增加时间步长
    
    // 更新坐标轴范围
    if (m_currentTime > 10) {
        m_customPlot->xAxis->setRange(m_currentTime - 10, m_currentTime);
    }
    
    m_customPlot->replot();
    
    // 更新状态显示（TVOC除以50显示）
    m_statusLabel->setText(QString("MQTT数据 - 温度: %1°C, 湿度: %2%, TVOC: %3 mg/m³")
                          .arg(QString::number(temperature, 'f', 2))
                          .arg(QString::number(humidity, 'f', 2))
                          .arg(QString::number(smoke / 50.0, 'f', 3)));
    m_statusLabel->setStyleSheet("QLabel { color: white; font-weight: bold; background-color: rgba(76, 175, 80, 150); padding: 4px; border-radius: 3px; }");
    
    qDebug() << "[widget3] 图表数据已更新 - 温度:" << temperature << "湿度:" << humidity << "TVOC:" << smoke << "mg/m³";
}

void widget3::updateRealTimeData(double value1, double value2, double value3)
{
    if (m_isRunning) {
        updateAllData(m_currentTime, value1, value2, value3);
        m_currentTime += 0.1;
        
        // 更新坐标轴范围
        if (m_currentTime > 10) {
            m_customPlot->xAxis->setRange(m_currentTime - 10, m_currentTime);
        }
        
        m_customPlot->replot();
        
        // 更新状态显示
        m_statusLabel->setText(QString("实时数据 - 值1: %.1f, 值2: %.1f, 值3: %.1f")
                              .arg(value1, value2, value3));
        m_statusLabel->setStyleSheet("QLabel { color: white; font-weight: bold; background-color: rgba(156, 39, 176, 150); padding: 4px; border-radius: 3px; }");
    }
}

void widget3::onIntervalChanged(int value)
{
    m_dataTimer->setInterval(value);
}
