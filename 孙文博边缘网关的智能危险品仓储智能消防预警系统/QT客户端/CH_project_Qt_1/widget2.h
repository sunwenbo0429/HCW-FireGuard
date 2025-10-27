#ifndef WIDGET2_H
#define WIDGET2_H

#include <QWidget>
#include <QPushButton>
#include "jdtmypushbutton.h"
#include "mqttclient.h"
#include <QResizeEvent>
#include <QJsonObject>
#include <QJsonDocument>
#include <QDebug>

namespace Ui {
class widget2;
}

class widget2 : public QWidget
{
    Q_OBJECT

public:
    explicit widget2(QWidget *parent = nullptr);
    ~widget2();
    
    // 设置共享的MQTT客户端（与主窗口共享连接）
    void setSharedMqttClient(MqttClient* client);
    
    // 烟雾警报消息显示接口
    void showSmokeAlarmMessage(const QString& message);
    
    // 新增：各类警报消息显示接口
    void showGasAlarmMessage(const QString& message);       // 气体警报 -> listWidget_c21
    void showHumidityAlarmMessage(const QString& message);  // 湿度警报 -> listWidget_c22
    void showTemperatureAlarmMessage(const QString& message); // 温度警报 -> listWidget_c23

protected:
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void on_pushButton_c311_clicked();
    
    // MQTT消息处理槽函数
    void onMqttMessageReceived(const QString &topic, const QString &message);
    void onMqttCommandReceived(const QString &command);

private:
    Ui::widget2 *ui;
    JdtMyPushButton* shuButton11;
    JdtMyPushButton* shuButton12;
    JdtMyPushButton* shuButton21;
    JdtMyPushButton* shuButton22;
    JdtMyPushButton* shuButton23;
    JdtMyPushButton* shuButton24;
    JdtMyPushButton* shuButton31;
    JdtMyPushButton* shuButton32;
    JdtMyPushButton* shuButton33;
    JdtMyPushButton* shuButton34;
    
    // MQTT客户端
    MqttClient* mqttClient;
    
    // 状态变量
    bool open_alarm_light;
    bool upload_alarm;
    bool close_ventilation;
    bool close_pipeline;           // 关闭输送管道
    bool open_secondary_alarm;     // 打开二级响应报警
    bool open_fire_extinguisher;   // 打开灭火器
    bool open_tertiary_alarm;      // 打开三级报警器
    bool open_tertiary_light;      // 打开三级报警灯
    bool open_alarm_vibration;     // 打开警报震动
    bool increase_fire_extinguisher; // 加大灭火器
    
    void updateButtonPosition();
    void sendJsonCommand(const QString& key, bool value);
    
    // 🔥 处理所有控制命令并自动同步UI (多端同步核心函数)
    void handleControlCommands(const QJsonObject &obj);

};

#endif // WIDGET2_H
