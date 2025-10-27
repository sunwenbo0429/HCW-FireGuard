#ifndef MQTTCLIENT_H
#define MQTTCLIENT_H

#include <QObject>
#include <QtMqtt/QMqttClient>
#include <QtMqtt/QMqttMessage>
#include <QtMqtt/QMqttSubscription>
#include <QJsonObject>
#include <QJsonDocument>
#include <QTimer>

class MqttClient : public QObject
{
    Q_OBJECT

public:
    explicit MqttClient(QObject *parent = nullptr);
    ~MqttClient();

    // 连接控制
    void connectToHost(const QString &host, quint16 port = 1883);
    void disconnectFromHost();
    bool isConnected() const;

    // 订阅和发布
    void subscribe(const QString &topic);
    void unsubscribe(const QString &topic);
    void publish(const QString &topic, const QString &message);
    void publish(const QString &topic, const QJsonObject &jsonData);

    // 设置客户端信息
    void setClientId(const QString &clientId);
    void setUsername(const QString &username);
    void setPassword(const QString &password);

    // 获取连接状态
    QString getConnectionStatus() const;

signals:
    // 连接状态信号
    void connected();
    void disconnected();
    void connectionError(const QString &error);

    // 消息信号
    void messageReceived(const QString &topic, const QString &message);
    void sensorDataReceived(const QJsonObject &data);
    void commandReceived(const QString &command);

    // 状态更新信号
    void statusChanged(const QString &status);
    
    // 警报信号
    void alarmReceived(const QString &alarmType, const QJsonObject &alarmData);
    void gasLeakAlarmReceived(const QJsonObject &data);
    void temperatureAlarmReceived(const QJsonObject &data);
    void humidityAlarmReceived(const QJsonObject &data);
    void smokeAlarmReceived(const QJsonObject &data);

public slots:
    // 发送传感器数据
    void sendSensorData(double temperature, double humidity, double smoke, double gas);
    void sendControlCommand(const QString &device, const QString &action);

private slots:
    void onConnected();
    void onDisconnected();
    void onStateChanged(QMqttClient::ClientState state);
    void onErrorChanged(QMqttClient::ClientError error);
    void onMessageReceived(const QByteArray &message, const QMqttTopicName &topic);

private:
    QMqttClient *m_client;
    QString m_clientId;
    QString m_username;
    QString m_password;
    QString m_host;
    quint16 m_port;

    // 主题定义
    static const QString TOPIC_SENSOR_DATA;
    static const QString TOPIC_CONTROL_COMMAND;
    static const QString TOPIC_STATUS;
    static const QString TOPIC_SUBSCRIBE_PATTERN;

    void setupClient();
    void parseMessage(const QString &topic, const QString &message);
    QJsonObject createSensorDataJson(double temp, double hum, double smoke, double gas);
};

#endif // MQTTCLIENT_H
