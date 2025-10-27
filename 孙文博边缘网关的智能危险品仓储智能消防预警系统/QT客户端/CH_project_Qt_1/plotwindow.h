#ifndef PLOTWINDOW_H
#define PLOTWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QTimer>
#include <QSpinBox>
#include <QGroupBox>
#include <QCheckBox>
#include <QSlider>
#include <QRandomGenerator>
#include <QComboBox>
#include <QColorDialog>
#include <QDoubleSpinBox>
#include <QGridLayout>
#include "qcustomplot.h"

class PlotWindow : public QWidget
{
    Q_OBJECT

public:
    explicit PlotWindow(QWidget *parent = nullptr);
    ~PlotWindow();

    // 数据更新接口
    void updateData(int lineIndex, double x, double y);
    void updateAllData(double x, double y1, double y2, double y3);
    void clearAllData();
    
    // MQTT数据更新接口
    void updateSensorData(double temp, double hum, double tvoc);

public slots:
    void startSimulation();
    void stopSimulation();
    void resetData();
    void onTimerTimeout();
    void onUpdateIntervalChanged(int interval);
    void onLineVisibilityChanged();
    
    // 新增的折线属性控制槽函数
    void onLineColorChanged();
    void onLineWidthChanged();
    void onLineStyleChanged();
    void onOffsetChanged();
    void onAmplitudeChanged();
    void onFrequencyChanged();

private:
    void setupUI();
    void setupPlot();
    void setupLineControls(QGridLayout *layout);
    void generateRandomData();
    void updateLineProperties();

private:
    QCustomPlot *m_customPlot;
    QTimer *m_dataTimer;
    
    // UI控件
    QPushButton *m_startButton;
    QPushButton *m_stopButton;
    QPushButton *m_resetButton;
    QSpinBox *m_intervalSpinBox;
    QCheckBox *m_line1CheckBox;
    QCheckBox *m_line2CheckBox;
    QCheckBox *m_line3CheckBox;
    QLabel *m_statusLabel;
    
    // 新增的折线属性控制控件
    // 颜色控制
    QPushButton *m_line1ColorButton;
    QPushButton *m_line2ColorButton;
    QPushButton *m_line3ColorButton;
    
    // 线宽控制
    QSlider *m_line1WidthSlider;
    QSlider *m_line2WidthSlider;
    QSlider *m_line3WidthSlider;
    QLabel *m_line1WidthLabel;
    QLabel *m_line2WidthLabel;
    QLabel *m_line3WidthLabel;
    
    // 线条样式控制
    QComboBox *m_line1StyleCombo;
    QComboBox *m_line2StyleCombo;
    QComboBox *m_line3StyleCombo;
    
    // 数据参数控制
    QDoubleSpinBox *m_line1OffsetSpinBox;
    QDoubleSpinBox *m_line2OffsetSpinBox;
    QDoubleSpinBox *m_line3OffsetSpinBox;
    
    QDoubleSpinBox *m_line1AmplitudeSpinBox;
    QDoubleSpinBox *m_line2AmplitudeSpinBox;
    QDoubleSpinBox *m_line3AmplitudeSpinBox;
    
    QDoubleSpinBox *m_line1FrequencySpinBox;
    QDoubleSpinBox *m_line2FrequencySpinBox;
    QDoubleSpinBox *m_line3FrequencySpinBox;
    
    // 数据相关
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
};

#endif // PLOTWINDOW_H
