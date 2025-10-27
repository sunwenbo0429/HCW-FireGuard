#include "plotwindow.h"
#include <QApplication>
#include <QMessageBox>
#include <QtMath>

PlotWindow::PlotWindow(QWidget *parent)
    : QWidget(parent)
    , m_customPlot(nullptr)
    , m_dataTimer(new QTimer(this))
    , m_currentTime(0.0)
    , m_maxDataPoints(100)
    , m_isRunning(false)
    , m_line1Offset(50.0)
    , m_line2Offset(30.0)
    , m_line3Offset(70.0)
    , m_line1Amplitude(20.0)
    , m_line2Amplitude(15.0)
    , m_line3Amplitude(25.0)
    , m_line1Frequency(0.5)
    , m_line2Frequency(0.8)
    , m_line3Frequency(0.3)
{
    setupUI();
    setupPlot();
    
    // 连接定时器
    connect(m_dataTimer, &QTimer::timeout, this, &PlotWindow::onTimerTimeout);
    
    // 设置默认更新间隔
    m_dataTimer->setInterval(100); // 100ms
}

PlotWindow::~PlotWindow()
{
    if (m_dataTimer->isActive()) {
        m_dataTimer->stop();
    }
}

void PlotWindow::setupUI()
{
    setWindowTitle("温度折线图01");
    setMinimumSize(1000, 700);
    
    // 主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // 基本控制面板
    QGroupBox *basicControlGroup = new QGroupBox("基本控制", this);
    QHBoxLayout *basicControlLayout = new QHBoxLayout(basicControlGroup);
    
    // 控制按钮
    m_startButton = new QPushButton("开始", this);
    m_stopButton = new QPushButton("停止", this);
    m_resetButton = new QPushButton("重置", this);
    
    m_startButton->setStyleSheet("QPushButton { background-color: #4CAF50; color: white; font-weight: bold; padding: 8px; border-radius: 4px; }");
    m_stopButton->setStyleSheet("QPushButton { background-color: #f44336; color: white; font-weight: bold; padding: 8px; border-radius: 4px; }");
    m_resetButton->setStyleSheet("QPushButton { background-color: #2196F3; color: white; font-weight: bold; padding: 8px; border-radius: 4px; }");
    
    // 更新间隔设置
    QLabel *intervalLabel = new QLabel("更新间隔(ms):", this);
    m_intervalSpinBox = new QSpinBox(this);
    m_intervalSpinBox->setRange(50, 2000);
    m_intervalSpinBox->setValue(100);
    m_intervalSpinBox->setSingleStep(50);
    
    // 状态标签
    m_statusLabel = new QLabel("状态: 已停止", this);
    m_statusLabel->setStyleSheet("QLabel { color: #666; font-weight: bold; }");
    
    // 添加到基本控制布局
    basicControlLayout->addWidget(m_startButton);
    basicControlLayout->addWidget(m_stopButton);
    basicControlLayout->addWidget(m_resetButton);
    basicControlLayout->addWidget(intervalLabel);
    basicControlLayout->addWidget(m_intervalSpinBox);
    basicControlLayout->addStretch();
    basicControlLayout->addWidget(m_statusLabel);
    
    // 折线属性控制面板
    QGroupBox *lineControlGroup = new QGroupBox("折线属性控制", this);
    QGridLayout *lineControlLayout = new QGridLayout(lineControlGroup);
    
    // 创建三条线的控制界面
    setupLineControls(lineControlLayout);
    
    // 创建绘图区域
    m_customPlot = new QCustomPlot(this);
    
    // 添加到主布局
    mainLayout->addWidget(basicControlGroup);
    mainLayout->addWidget(lineControlGroup);
    mainLayout->addWidget(m_customPlot, 1); // 绘图区域占据剩余空间
    
    // 连接基本控制信号槽
    connect(m_startButton, &QPushButton::clicked, this, &PlotWindow::startSimulation);
    connect(m_stopButton, &QPushButton::clicked, this, &PlotWindow::stopSimulation);
    connect(m_resetButton, &QPushButton::clicked, this, &PlotWindow::resetData);
    connect(m_intervalSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &PlotWindow::onUpdateIntervalChanged);
}

void PlotWindow::setupLineControls(QGridLayout *layout)
{
    // 表头
    layout->addWidget(new QLabel("线条"), 0, 0);
    layout->addWidget(new QLabel("显示"), 0, 1);
    layout->addWidget(new QLabel("颜色"), 0, 2);
    layout->addWidget(new QLabel("线宽"), 0, 3);
    layout->addWidget(new QLabel("样式"), 0, 4);
    layout->addWidget(new QLabel("偏移量"), 0, 5);
    layout->addWidget(new QLabel("振幅"), 0, 6);
    layout->addWidget(new QLabel("频率"), 0, 7);
    
    // 温度传感器（红色线）
    layout->addWidget(new QLabel("温度传感器 (°C)"), 1, 0);
    
    m_line1CheckBox = new QCheckBox(this);
    m_line1CheckBox->setChecked(true);
    layout->addWidget(m_line1CheckBox, 1, 1);
    
    m_line1ColorButton = new QPushButton(this);
    m_line1ColorButton->setFixedSize(30, 25);
    m_line1ColorButton->setStyleSheet("QPushButton { background-color: red; border: 1px solid black; }");
    layout->addWidget(m_line1ColorButton, 1, 2);
    
    m_line1WidthSlider = new QSlider(Qt::Horizontal, this);
    m_line1WidthSlider->setRange(1, 10);
    m_line1WidthSlider->setValue(2);
    m_line1WidthLabel = new QLabel("2", this);
    QHBoxLayout *width1Layout = new QHBoxLayout();
    width1Layout->addWidget(m_line1WidthSlider);
    width1Layout->addWidget(m_line1WidthLabel);
    QWidget *width1Widget = new QWidget();
    width1Widget->setLayout(width1Layout);
    layout->addWidget(width1Widget, 1, 3);
    
    m_line1StyleCombo = new QComboBox(this);
    m_line1StyleCombo->addItems({"实线", "虚线", "点线", "点划线"});
    layout->addWidget(m_line1StyleCombo, 1, 4);
    
    m_line1OffsetSpinBox = new QDoubleSpinBox(this);
    m_line1OffsetSpinBox->setRange(0, 100);
    m_line1OffsetSpinBox->setValue(50.0);
    m_line1OffsetSpinBox->setSingleStep(1.0);
    layout->addWidget(m_line1OffsetSpinBox, 1, 5);
    
    m_line1AmplitudeSpinBox = new QDoubleSpinBox(this);
    m_line1AmplitudeSpinBox->setRange(0, 50);
    m_line1AmplitudeSpinBox->setValue(20.0);
    m_line1AmplitudeSpinBox->setSingleStep(1.0);
    layout->addWidget(m_line1AmplitudeSpinBox, 1, 6);
    
    m_line1FrequencySpinBox = new QDoubleSpinBox(this);
    m_line1FrequencySpinBox->setRange(0.1, 5.0);
    m_line1FrequencySpinBox->setValue(0.5);
    m_line1FrequencySpinBox->setSingleStep(0.1);
    layout->addWidget(m_line1FrequencySpinBox, 1, 7);
    
    // 湿度传感器（绿色线）
    layout->addWidget(new QLabel("湿度传感器 (%)"), 2, 0);
    
    m_line2CheckBox = new QCheckBox(this);
    m_line2CheckBox->setChecked(true);
    layout->addWidget(m_line2CheckBox, 2, 1);
    
    m_line2ColorButton = new QPushButton(this);
    m_line2ColorButton->setFixedSize(30, 25);
    m_line2ColorButton->setStyleSheet("QPushButton { background-color: green; border: 1px solid black; }");
    layout->addWidget(m_line2ColorButton, 2, 2);
    
    m_line2WidthSlider = new QSlider(Qt::Horizontal, this);
    m_line2WidthSlider->setRange(1, 10);
    m_line2WidthSlider->setValue(2);
    m_line2WidthLabel = new QLabel("2", this);
    QHBoxLayout *width2Layout = new QHBoxLayout();
    width2Layout->addWidget(m_line2WidthSlider);
    width2Layout->addWidget(m_line2WidthLabel);
    QWidget *width2Widget = new QWidget();
    width2Widget->setLayout(width2Layout);
    layout->addWidget(width2Widget, 2, 3);
    
    m_line2StyleCombo = new QComboBox(this);
    m_line2StyleCombo->addItems({"实线", "虚线", "点线", "点划线"});
    layout->addWidget(m_line2StyleCombo, 2, 4);
    
    m_line2OffsetSpinBox = new QDoubleSpinBox(this);
    m_line2OffsetSpinBox->setRange(0, 100);
    m_line2OffsetSpinBox->setValue(30.0);
    m_line2OffsetSpinBox->setSingleStep(1.0);
    layout->addWidget(m_line2OffsetSpinBox, 2, 5);
    
    m_line2AmplitudeSpinBox = new QDoubleSpinBox(this);
    m_line2AmplitudeSpinBox->setRange(0, 50);
    m_line2AmplitudeSpinBox->setValue(15.0);
    m_line2AmplitudeSpinBox->setSingleStep(1.0);
    layout->addWidget(m_line2AmplitudeSpinBox, 2, 6);
    
    m_line2FrequencySpinBox = new QDoubleSpinBox(this);
    m_line2FrequencySpinBox->setRange(0.1, 5.0);
    m_line2FrequencySpinBox->setValue(0.8);
    m_line2FrequencySpinBox->setSingleStep(0.1);
    layout->addWidget(m_line2FrequencySpinBox, 2, 7);
    
    // 三合一传感器（蓝色线）
    layout->addWidget(new QLabel("三合一传感器 (综合)"), 3, 0);
    
    m_line3CheckBox = new QCheckBox(this);
    m_line3CheckBox->setChecked(true);
    layout->addWidget(m_line3CheckBox, 3, 1);
    
    m_line3ColorButton = new QPushButton(this);
    m_line3ColorButton->setFixedSize(30, 25);
    m_line3ColorButton->setStyleSheet("QPushButton { background-color: blue; border: 1px solid black; }");
    layout->addWidget(m_line3ColorButton, 3, 2);
    
    m_line3WidthSlider = new QSlider(Qt::Horizontal, this);
    m_line3WidthSlider->setRange(1, 10);
    m_line3WidthSlider->setValue(2);
    m_line3WidthLabel = new QLabel("2", this);
    QHBoxLayout *width3Layout = new QHBoxLayout();
    width3Layout->addWidget(m_line3WidthSlider);
    width3Layout->addWidget(m_line3WidthLabel);
    QWidget *width3Widget = new QWidget();
    width3Widget->setLayout(width3Layout);
    layout->addWidget(width3Widget, 3, 3);
    
    m_line3StyleCombo = new QComboBox(this);
    m_line3StyleCombo->addItems({"实线", "虚线", "点线", "点划线"});
    layout->addWidget(m_line3StyleCombo, 3, 4);
    
    m_line3OffsetSpinBox = new QDoubleSpinBox(this);
    m_line3OffsetSpinBox->setRange(0, 100);
    m_line3OffsetSpinBox->setValue(70.0);
    m_line3OffsetSpinBox->setSingleStep(1.0);
    layout->addWidget(m_line3OffsetSpinBox, 3, 5);
    
    m_line3AmplitudeSpinBox = new QDoubleSpinBox(this);
    m_line3AmplitudeSpinBox->setRange(0, 50);
    m_line3AmplitudeSpinBox->setValue(25.0);
    m_line3AmplitudeSpinBox->setSingleStep(1.0);
    layout->addWidget(m_line3AmplitudeSpinBox, 3, 6);
    
    m_line3FrequencySpinBox = new QDoubleSpinBox(this);
    m_line3FrequencySpinBox->setRange(0.1, 5.0);
    m_line3FrequencySpinBox->setValue(0.3);
    m_line3FrequencySpinBox->setSingleStep(0.1);
    layout->addWidget(m_line3FrequencySpinBox, 3, 7);
    
    // 连接信号槽
    connect(m_line1CheckBox, &QCheckBox::toggled, this, &PlotWindow::onLineVisibilityChanged);
    connect(m_line2CheckBox, &QCheckBox::toggled, this, &PlotWindow::onLineVisibilityChanged);
    connect(m_line3CheckBox, &QCheckBox::toggled, this, &PlotWindow::onLineVisibilityChanged);
    
    connect(m_line1ColorButton, &QPushButton::clicked, this, &PlotWindow::onLineColorChanged);
    connect(m_line2ColorButton, &QPushButton::clicked, this, &PlotWindow::onLineColorChanged);
    connect(m_line3ColorButton, &QPushButton::clicked, this, &PlotWindow::onLineColorChanged);
    
    connect(m_line1WidthSlider, &QSlider::valueChanged, this, &PlotWindow::onLineWidthChanged);
    connect(m_line2WidthSlider, &QSlider::valueChanged, this, &PlotWindow::onLineWidthChanged);
    connect(m_line3WidthSlider, &QSlider::valueChanged, this, &PlotWindow::onLineWidthChanged);
    
    connect(m_line1StyleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PlotWindow::onLineStyleChanged);
    connect(m_line2StyleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PlotWindow::onLineStyleChanged);
    connect(m_line3StyleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &PlotWindow::onLineStyleChanged);
    
    connect(m_line1OffsetSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &PlotWindow::onOffsetChanged);
    connect(m_line2OffsetSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &PlotWindow::onOffsetChanged);
    connect(m_line3OffsetSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &PlotWindow::onOffsetChanged);
    
    connect(m_line1AmplitudeSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &PlotWindow::onAmplitudeChanged);
    connect(m_line2AmplitudeSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &PlotWindow::onAmplitudeChanged);
    connect(m_line3AmplitudeSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &PlotWindow::onAmplitudeChanged);
    
    connect(m_line1FrequencySpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &PlotWindow::onFrequencyChanged);
    connect(m_line2FrequencySpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &PlotWindow::onFrequencyChanged);
    connect(m_line3FrequencySpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &PlotWindow::onFrequencyChanged);
}

void PlotWindow::setupPlot()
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
    
    // 设置坐标轴标签
    m_customPlot->xAxis->setLabel("时间 (秒)");
    m_customPlot->yAxis->setLabel("数值 (°C/% /mg/m³)");
    
    // 设置坐标轴范围
    m_customPlot->xAxis->setRange(0, 10);
    m_customPlot->yAxis->setRange(0, 100);  // Y轴范围：温度0-50°C，湿度0-100%，TVOC 0-5 mg/m³
    
    // 显示图例
    m_customPlot->legend->setVisible(true);
    m_customPlot->legend->setFont(QFont("Arial", 9));
    
    // 设置背景色
    m_customPlot->setBackground(QBrush(QColor(240, 240, 240)));
}

void PlotWindow::startSimulation()
{
    if (!m_isRunning) {
        m_isRunning = true;
        m_dataTimer->start();
        m_statusLabel->setText("状态: 运行中");
        m_statusLabel->setStyleSheet("QLabel { color: green; font-weight: bold; }");
        m_startButton->setEnabled(false);
        m_stopButton->setEnabled(true);
    }
}

void PlotWindow::stopSimulation()
{
    if (m_isRunning) {
        m_isRunning = false;
        m_dataTimer->stop();
        m_statusLabel->setText("状态: 已停止");
        m_statusLabel->setStyleSheet("QLabel { color: #666; font-weight: bold; }");
        m_startButton->setEnabled(true);
        m_stopButton->setEnabled(false);
    }
}

void PlotWindow::resetData()
{
    stopSimulation();
    clearAllData();
    m_currentTime = 0.0;
    
    // 重置坐标轴范围
    m_customPlot->xAxis->setRange(0, 10);
    m_customPlot->yAxis->setRange(0, 3500);
    m_customPlot->replot();
    
    m_statusLabel->setText("状态: 已重置");
    m_statusLabel->setStyleSheet("QLabel { color: blue; font-weight: bold; }");
}

void PlotWindow::onTimerTimeout()
{
    // 不再生成模拟数据，只等待真实的MQTT数据通过updateSensorData()传入
    // generateRandomData(); // 已删除模拟数据生成
    
    // 自动调整X轴范围以显示最新数据
    if (m_currentTime > 10) {
        m_customPlot->xAxis->setRange(m_currentTime - 10, m_currentTime);
    }
    
    m_customPlot->replot();
}

void PlotWindow::onUpdateIntervalChanged(int interval)
{
    m_dataTimer->setInterval(interval);
}


void PlotWindow::updateData(int lineIndex, double x, double y)
{
    if (lineIndex >= 0 && lineIndex < m_customPlot->graphCount()) {
        m_customPlot->graph(lineIndex)->addData(x, y);
        
        // 限制数据点数量以避免内存问题
        if (m_customPlot->graph(lineIndex)->dataCount() > m_maxDataPoints) {
            m_customPlot->graph(lineIndex)->clearData();
        }
    }
}

void PlotWindow::updateAllData(double x, double y1, double y2, double y3)
{
    updateData(0, x, y1);
    updateData(1, x, y2);
    updateData(2, x, y3);
}

void PlotWindow::clearAllData()
{
    for (int i = 0; i < m_customPlot->graphCount(); ++i) {
        m_customPlot->graph(i)->clearData();
    }
}

void PlotWindow::generateRandomData()
{
    m_currentTime += 0.1; // 每次增加0.1秒
    
    // 生成三条不同的模拟数据
    // 第一条线：温度传感器数据（带正弦波动）- 范围：15-35°C
    double temp = 25.0 + 8.0 * qSin(m_line1Frequency * m_currentTime) + 
                  (QRandomGenerator::global()->bounded(4) - 2); // 添加随机噪声
    
    // 第二条线：湿度传感器数据（带余弦波动）- 范围：30-80%
    double humidity = 55.0 + 20.0 * qCos(m_line2Frequency * m_currentTime) + 
                      (QRandomGenerator::global()->bounded(6) - 3);
    
    // 第三条线：TVOC数据（原始值）- 范围：0.001-0.050 mg/m³
    double concentration = 0.020 + 0.015 * qSin(m_line3Frequency * m_currentTime * 2) * 
                          qCos(m_line3Frequency * m_currentTime) + 
                          (QRandomGenerator::global()->bounded(100) - 50) * 0.0001;
    
    // 确保数值在合理范围内
    temp = qBound(10.0, temp, 40.0);           // 温度范围：10-40°C
    humidity = qBound(20.0, humidity, 90.0);   // 湿度范围：20-90%
    concentration = qBound(0.001, concentration, 0.050);  // TVOC范围：0.001-0.050 mg/m³
    
    // 更新数据
    updateAllData(m_currentTime, temp, humidity, concentration);
    
    // 限制每条线的数据点数量
    for (int i = 0; i < m_customPlot->graphCount(); ++i) {
        QCPGraph *graph = m_customPlot->graph(i);
        if (graph->dataCount() > m_maxDataPoints) {
            // 移除旧数据点 - 保留最近10秒的数据
            // 注意：简化版本的QCustomPlot可能没有removeDataBefore方法
            // 这里我们简单地清空并重新添加最近的数据
            if (graph->dataCount() > m_maxDataPoints * 1.2) {
                graph->clearData();
            }
        }
    }
}

void PlotWindow::onLineVisibilityChanged()
{
    QCheckBox *checkBox = qobject_cast<QCheckBox*>(sender());
    if (!checkBox) return;
    
    bool visible = checkBox->isChecked();
    
    // 更新对应线条的可见性
    if (checkBox == m_line1CheckBox && m_customPlot->graphCount() > 0) {
        m_customPlot->graph(0)->setVisible(visible);
    } else if (checkBox == m_line2CheckBox && m_customPlot->graphCount() > 1) {
        m_customPlot->graph(1)->setVisible(visible);
    } else if (checkBox == m_line3CheckBox && m_customPlot->graphCount() > 2) {
        m_customPlot->graph(2)->setVisible(visible);
    }
    m_customPlot->replot();
}

void PlotWindow::onLineColorChanged()
{
    QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;
    
    QColor color = QColorDialog::getColor(Qt::white, this, "选择线条颜色");
    if (color.isValid()) {
        QString colorStyle = QString("QPushButton { background-color: %1; border: 1px solid black; }").arg(color.name());
        button->setStyleSheet(colorStyle);
        
        // 更新对应的线条颜色
        if (button == m_line1ColorButton && m_customPlot->graphCount() > 0) {
            QPen pen = m_customPlot->graph(0)->pen();
            pen.setColor(color);
            m_customPlot->graph(0)->setPen(pen);
        } else if (button == m_line2ColorButton && m_customPlot->graphCount() > 1) {
            QPen pen = m_customPlot->graph(1)->pen();
            pen.setColor(color);
            m_customPlot->graph(1)->setPen(pen);
        } else if (button == m_line3ColorButton && m_customPlot->graphCount() > 2) {
            QPen pen = m_customPlot->graph(2)->pen();
            pen.setColor(color);
            m_customPlot->graph(2)->setPen(pen);
        }
        m_customPlot->replot();
    }
}

void PlotWindow::onLineWidthChanged()
{
    QSlider *slider = qobject_cast<QSlider*>(sender());
    if (!slider) return;
    
    int width = slider->value();
    
    // 更新对应的标签和线条宽度
    if (slider == m_line1WidthSlider) {
        m_line1WidthLabel->setText(QString::number(width));
        if (m_customPlot->graphCount() > 0) {
            QPen pen = m_customPlot->graph(0)->pen();
            pen.setWidth(width);
            m_customPlot->graph(0)->setPen(pen);
        }
    } else if (slider == m_line2WidthSlider) {
        m_line2WidthLabel->setText(QString::number(width));
        if (m_customPlot->graphCount() > 1) {
            QPen pen = m_customPlot->graph(1)->pen();
            pen.setWidth(width);
            m_customPlot->graph(1)->setPen(pen);
        }
    } else if (slider == m_line3WidthSlider) {
        m_line3WidthLabel->setText(QString::number(width));
        if (m_customPlot->graphCount() > 2) {
            QPen pen = m_customPlot->graph(2)->pen();
            pen.setWidth(width);
            m_customPlot->graph(2)->setPen(pen);
        }
    }
    m_customPlot->replot();
}

void PlotWindow::onLineStyleChanged()
{
    QComboBox *combo = qobject_cast<QComboBox*>(sender());
    if (!combo) return;
    
    Qt::PenStyle style = Qt::SolidLine;
    switch (combo->currentIndex()) {
        case 0: style = Qt::SolidLine; break;
        case 1: style = Qt::DashLine; break;
        case 2: style = Qt::DotLine; break;
        case 3: style = Qt::DashDotLine; break;
    }
    
    // 更新对应的线条样式
    if (combo == m_line1StyleCombo && m_customPlot->graphCount() > 0) {
        QPen pen = m_customPlot->graph(0)->pen();
        pen.setStyle(style);
        m_customPlot->graph(0)->setPen(pen);
    } else if (combo == m_line2StyleCombo && m_customPlot->graphCount() > 1) {
        QPen pen = m_customPlot->graph(1)->pen();
        pen.setStyle(style);
        m_customPlot->graph(1)->setPen(pen);
    } else if (combo == m_line3StyleCombo && m_customPlot->graphCount() > 2) {
        QPen pen = m_customPlot->graph(2)->pen();
        pen.setStyle(style);
        m_customPlot->graph(2)->setPen(pen);
    }
    m_customPlot->replot();
}

void PlotWindow::onOffsetChanged()
{
    QDoubleSpinBox *spinBox = qobject_cast<QDoubleSpinBox*>(sender());
    if (!spinBox) return;
    
    double value = spinBox->value();
    
    // 更新对应的偏移量
    if (spinBox == m_line1OffsetSpinBox) {
        m_line1Offset = value;
    } else if (spinBox == m_line2OffsetSpinBox) {
        m_line2Offset = value;
    } else if (spinBox == m_line3OffsetSpinBox) {
        m_line3Offset = value;
    }
}

void PlotWindow::onAmplitudeChanged()
{
    QDoubleSpinBox *spinBox = qobject_cast<QDoubleSpinBox*>(sender());
    if (!spinBox) return;
    
    double value = spinBox->value();
    
    // 更新对应的振幅
    if (spinBox == m_line1AmplitudeSpinBox) {
        m_line1Amplitude = value;
    } else if (spinBox == m_line2AmplitudeSpinBox) {
        m_line2Amplitude = value;
    } else if (spinBox == m_line3AmplitudeSpinBox) {
        m_line3Amplitude = value;
    }
}

void PlotWindow::onFrequencyChanged()
{
    QDoubleSpinBox *spinBox = qobject_cast<QDoubleSpinBox*>(sender());
    if (!spinBox) return;
    
    double value = spinBox->value();
    
    // 更新对应的频率
    if (spinBox == m_line1FrequencySpinBox) {
        m_line1Frequency = value;
    } else if (spinBox == m_line2FrequencySpinBox) {
        m_line2Frequency = value;
    } else if (spinBox == m_line3FrequencySpinBox) {
        m_line3Frequency = value;
    }
}

void PlotWindow::updateLineProperties()
{
    // 这个方法可以用于批量更新线条属性
    if (m_customPlot->graphCount() >= 3) {
        // 更新线条1
        QPen pen1 = m_customPlot->graph(0)->pen();
        pen1.setWidth(m_line1WidthSlider->value());
        m_customPlot->graph(0)->setPen(pen1);
        
        // 更新线条2
        QPen pen2 = m_customPlot->graph(1)->pen();
        pen2.setWidth(m_line2WidthSlider->value());
        m_customPlot->graph(1)->setPen(pen2);
        
        // 更新线条3
        QPen pen3 = m_customPlot->graph(2)->pen();
        pen3.setWidth(m_line3WidthSlider->value());
        m_customPlot->graph(2)->setPen(pen3);
        
        m_customPlot->replot();
    }
}

void PlotWindow::updateSensorData(double temp, double hum, double tvoc)
{
    // 更新时间（秒）
    m_currentTime += 0.1;
    
    // 更新温度数据到第一条线（红色）
    updateData(0, m_currentTime, temp);
    
    // 更新湿度数据到第二条线（绿色）
    updateData(1, m_currentTime, hum);
    
    // 更新TVOC数据到第三条线（蓝色），使用原始值（Y轴刻度显示原始值）
    updateData(2, m_currentTime, tvoc);
    
    qDebug() << "[PlotWindow] 更新传感器数据 - 温度:" << temp << "湿度:" << hum << "TVOC:" << tvoc << "mg/m³";
    
    // 自动调整X轴范围以显示最新数据
    if (m_currentTime > 10) {
        m_customPlot->xAxis->setRange(m_currentTime - 10, m_currentTime);
    }
    
    // 限制每条线的数据点数量
    for (int i = 0; i < 3; ++i) {  // 处理三条线（温度、湿度、TVOC）
        QCPGraph *graph = m_customPlot->graph(i);
        if (graph && graph->dataCount() > m_maxDataPoints) {
            if (graph->dataCount() > m_maxDataPoints * 1.2) {
                graph->clearData();
            }
        }
    }
    
    // 重绘图表
    m_customPlot->replot();
}
