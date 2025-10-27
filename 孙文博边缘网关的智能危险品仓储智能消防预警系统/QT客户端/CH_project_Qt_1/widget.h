#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QSpinBox>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QMessageBox>
#include <QTimer>
#include <QDateTime>
#include <QMap>
#include "widget2.h"
#include "widget3.h"
#include "plotwindow.h"
#include "mqttclient.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_pushButton_pic_clicked();
    void on_pushButton_data_clicked();
    void openPlotWindow();
    
    // MQTT相关槽函数
    void on_pushButton_connect_clicked();
    void on_pushButton_disconnect_clicked();
    void on_pushButton_send_test_clicked();
    void on_pushButton_send_message_clicked();
    void onMqttConnected();
    void onMqttDisconnected();
    void onMqttError(const QString &error);
    void onMqttStatusChanged(const QString &status);
    void onMqttMessageReceived(const QString &topic, const QString &message);
    void onSensorDataReceived(const QJsonObject &data);
    void onCommandReceived(const QString &command);
    
    // 警报处理槽函数
    void onAlarmReceived(const QString &alarmType, const QJsonObject &alarmData);
    void onGasLeakAlarm(const QJsonObject &data);
    void onTemperatureAlarm(const QJsonObject &data);
    void onHumidityAlarm(const QJsonObject &data);
    void onSmokeAlarm(const QJsonObject &data);
    void checkAlarmTimeout();

private:
    Ui::Widget *ui;
    QStackedWidget *stack;
    widget2* w2;
    widget3* w3;
    PlotWindow* plotWindow;
    
    // MQTT相关成员
    MqttClient* m_mqttClient;
    
    // 缓存最新的传感器数据
    double m_lastTemp;
    double m_lastHum;
    double m_lastTvoc;
    
    // 警报相关成员
    QTimer* m_alarmTimer;
    QMap<QString, QDateTime> m_alarmLastReceived;
    QMap<QString, bool> m_alarmActive;
    QMap<QString, bool> m_alarmDialogShown;  // 跟踪每种警报是否已弹窗
    static const int ALARM_TIMEOUT_SECONDS = 30;
    
    void setupMqttUI();
    void connectMqttSignals();
    void appendMqttMessage(const QString &message);
    
    // 警报处理方法
    void showAlarmDialog(const QString &title, const QString &message, int level, const QString &alarmType);
    void updateAlarmDisplay(const QString &alarmType, const QString &message, bool isActive);
    void clearAlarmDisplay(const QString &alarmType);
    QString getAlarmTypeName(const QString &alarmType);

};
#endif // WIDGET_H
