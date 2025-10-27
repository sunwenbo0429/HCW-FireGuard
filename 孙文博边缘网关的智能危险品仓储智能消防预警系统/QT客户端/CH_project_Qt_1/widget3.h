#ifndef WIDGET3_H
#define WIDGET3_H

#include <QWidget>
#include <QTimer>
#include <QRandomGenerator>
#include <QDateTime>
#include <QPushButton>
#include <QSpinBox>
#include <QLabel>
#include "qcustomplot.h"

namespace Ui {
    class widget3;
}

class widget3 : public QWidget
{
    Q_OBJECT

public:
    explicit widget3(QWidget *parent = nullptr);
    ~widget3();

    // 启动和停止图表功能
    void startChart();
    void stopChart();
    void resetChart();
    
    // MQTT数据接收接口
    void updateSensorData(double temperature, double humidity, double smoke);
    void updateRealTimeData(double value1, double value2, double value3);

private slots:
    void updateChartData();
    void onStartButtonClicked();
    void onStopButtonClicked();
    void onResetButtonClicked();
    void onIntervalChanged(int value);

private:
    Ui::widget3 *ui;

    // QCustomPlot 相关成员变量
    QCustomPlot *m_customPlot;
    QTimer *m_dataTimer;
    double m_currentTime;
    int m_maxDataPoints;
    bool m_isRunning;
    
    // 三条线的数据生成参数
    double m_line1Offset;
    double m_line2Offset;
    double m_line3Offset;
    double m_line1Amplitude;
    double m_line2Amplitude;
    double m_line3Amplitude;
    double m_line1Frequency;
    double m_line2Frequency;
    double m_line3Frequency;
    
    // MQTT数据模式
    bool m_mqttDataMode;
    double m_lastTemperature;
    double m_lastHumidity;
    double m_lastSmoke;
    
    // 图表内部控制按钮
    QPushButton *m_startButton;
    QPushButton *m_stopButton;
    QPushButton *m_resetButton;
    QSpinBox *m_intervalSpinBox;
    QLabel *m_statusLabel;
    
    void initChart();
    void setupPlot();
    void generateRandomData();
    void updateData(int lineIndex, double x, double y);
    void updateAllData(double x, double y1, double y2, double y3);
    void clearAllData();
    void setupControlPanel();
    void setupChartButtons();
    Qt::PenStyle getLineStyle(int index);
};

#endif // WIDGET3_H
