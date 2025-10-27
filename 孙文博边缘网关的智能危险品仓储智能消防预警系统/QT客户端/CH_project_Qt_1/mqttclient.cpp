#include "mqttclient.h"
#include <QDebug>
#include <QJsonArray>
#include <QDateTime>

// 主题定义
const QString MqttClient::TOPIC_SENSOR_DATA = "home/sensor/data";
const QString MqttClient::TOPIC_CONTROL_COMMAND = "home/control/command";
const QString MqttClient::TOPIC_STATUS = "home/status";
const QString MqttClient::TOPIC_SUBSCRIBE_PATTERN = "home/+/data";

MqttClient::MqttClient(QObject *parent)
    : QObject(parent)
    , m_client(nullptr)
    , m_clientId("QtSmartHome")
    , m_port(1883)
{
    setupClient();
}

MqttClient::~MqttClient()
{
    if (m_client) {
        if (m_client->state() == QMqttClient::Connected) {
            m_client->disconnectFromHost();
        }
        delete m_client;
    }
}

void MqttClient::setupClient()
{
    m_client = new QMqttClient(this);
    
    // 连接信号槽
    connect(m_client, &QMqttClient::connected, this, &MqttClient::onConnected);
    connect(m_client, &QMqttClient::disconnected, this, &MqttClient::onDisconnected);
    connect(m_client, &QMqttClient::stateChanged, this, &MqttClient::onStateChanged);
    connect(m_client, &QMqttClient::errorChanged, this, &MqttClient::onErrorChanged);
    connect(m_client, &QMqttClient::messageReceived, this, &MqttClient::onMessageReceived);
}

void MqttClient::connectToHost(const QString &host, quint16 port)
{
    if (!m_client) {
        setupClient();
    }

    m_host = host;
    m_port = port;

    m_client->setHostname(host);
    m_client->setPort(port);
    m_client->setClientId(m_clientId);
    
    if (!m_username.isEmpty()) {
        m_client->setUsername(m_username);
    }
    if (!m_password.isEmpty()) {
        m_client->setPassword(m_password);
    }

    qDebug() << "正在连接到MQTT服务器:" << host << ":" << port;
    emit statusChanged(QString("正在连接到 %1:%2...").arg(host).arg(port));
    
    m_client->connectToHost();
}

void MqttClient::disconnectFromHost()
{
    if (m_client && m_client->state() == QMqttClient::Connected) {
        qDebug() << "断开MQTT连接";
        emit statusChanged("正在断开连接...");
        m_client->disconnectFromHost();
    }
}

bool MqttClient::isConnected() const
{
    return m_client && m_client->state() == QMqttClient::Connected;
}

void MqttClient::subscribe(const QString &topic)
{
    if (!isConnected()) {
        qWarning() << "MQTT未连接，无法订阅主题:" << topic;
        return;
    }

    auto subscription = m_client->subscribe(topic);
    if (!subscription) {
        qWarning() << "❌ 订阅主题失败:" << topic;
        emit statusChanged(QString("订阅失败: %1").arg(topic));
        return;
    }

    qDebug() << "✓ 成功订阅主题:" << topic;
    emit statusChanged(QString("已订阅主题: %1").arg(topic));
}

void MqttClient::unsubscribe(const QString &topic)
{
    if (!isConnected()) {
        return;
    }

    m_client->unsubscribe(topic);
    qDebug() << "取消订阅主题:" << topic;
}

void MqttClient::publish(const QString &topic, const QString &message)
{
    if (!isConnected()) {
        qWarning() << "MQTT未连接，无法发布消息到主题:" << topic;
        return;
    }

    m_client->publish(topic, message.toUtf8());
    qDebug() << "发布消息到" << topic << ":" << message;
}

void MqttClient::publish(const QString &topic, const QJsonObject &jsonData)
{
    QJsonDocument doc(jsonData);
    QString message = doc.toJson(QJsonDocument::Compact);
    publish(topic, message);
}

void MqttClient::setClientId(const QString &clientId)
{
    m_clientId = clientId;
}

void MqttClient::setUsername(const QString &username)
{
    m_username = username;
}

void MqttClient::setPassword(const QString &password)
{
    m_password = password;
}

QString MqttClient::getConnectionStatus() const
{
    if (!m_client) {
        return "未初始化";
    }

    switch (m_client->state()) {
    case QMqttClient::Disconnected:
        return "已断开";
    case QMqttClient::Connecting:
        return "连接中";
    case QMqttClient::Connected:
        return QString("已连接到 %1:%2").arg(m_host).arg(m_port);
    default:
        return "未知状态";
    }
}

void MqttClient::sendSensorData(double temperature, double humidity, double smoke, double gas)
{
    QJsonObject data = createSensorDataJson(temperature, humidity, smoke, gas);
    publish(TOPIC_SENSOR_DATA, data);
}

void MqttClient::sendControlCommand(const QString &device, const QString &action)
{
    QJsonObject command;
    command["device"] = device;
    command["action"] = action;
    command["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    
    publish(TOPIC_CONTROL_COMMAND, command);
}

void MqttClient::onConnected()
{
    qDebug() << "========================================";
    qDebug() << "✓ MQTT连接成功！";
    qDebug() << "  服务器:" << m_host << ":" << m_port;
    qDebug() << "  客户端ID:" << m_clientId;
    qDebug() << "========================================";
    
    emit connected();
    emit statusChanged("已连接");
    
    // 自动订阅相关主题
    qDebug() << "开始订阅主题...";
    subscribe(TOPIC_SUBSCRIBE_PATTERN);  // home/+/data
    subscribe("test1");
    subscribe("test2");
    subscribe("linux");
    subscribe("home/control/command");
    subscribe("home/alarm/smoke");  // 烟雾警报主题
    
    // 订阅三个警报主题
    subscribe("home/alarm/gas_leak");      // 气体泄漏警报
    subscribe("home/alarm/temperature");   // 温度警报
    subscribe("home/alarm/humidity");      // 湿度警报
    
    qDebug() << "订阅完成（包括3个新警报主题）！";
    qDebug() << "========================================";
}

void MqttClient::onDisconnected()
{
    qDebug() << "MQTT连接断开";
    emit disconnected();
    emit statusChanged("已断开连接");
}

void MqttClient::onStateChanged(QMqttClient::ClientState state)
{
    QString stateStr;
    switch (state) {
    case QMqttClient::Disconnected:
        stateStr = "已断开";
        break;
    case QMqttClient::Connecting:
        stateStr = "连接中";
        break;
    case QMqttClient::Connected:
        stateStr = "已连接";
        break;
    }
    
    qDebug() << "MQTT状态变化:" << stateStr;
    emit statusChanged(stateStr);
}

void MqttClient::onErrorChanged(QMqttClient::ClientError error)
{
    QString errorStr;
    switch (error) {
    case QMqttClient::NoError:
        return;
    case QMqttClient::InvalidProtocolVersion:
        errorStr = "无效的协议版本";
        break;
    case QMqttClient::IdRejected:
        errorStr = "客户端ID被拒绝";
        break;
    case QMqttClient::ServerUnavailable:
        errorStr = "服务器不可用";
        break;
    case QMqttClient::BadUsernameOrPassword:
        errorStr = "用户名或密码错误";
        break;
    case QMqttClient::NotAuthorized:
        errorStr = "未授权";
        break;
    case QMqttClient::TransportInvalid:
        errorStr = "传输无效";
        break;
    case QMqttClient::ProtocolViolation:
        errorStr = "协议违规";
        break;
    case QMqttClient::UnknownError:
    default:
        errorStr = "未知错误";
        break;
    }
    
    qWarning() << "MQTT错误:" << errorStr;
    emit connectionError(errorStr);
    emit statusChanged(QString("错误: %1").arg(errorStr));
}

void MqttClient::onMessageReceived(const QByteArray &message, const QMqttTopicName &topic)
{
    QString topicStr = topic.name();
    QString messageStr = QString::fromUtf8(message);
    
    qDebug() << "========================================";
    qDebug() << "📨 收到MQTT消息";
    qDebug() << "  主题:" << topicStr;
    qDebug() << "  内容:" << messageStr;
    qDebug() << "========================================";
    
    emit messageReceived(topicStr, messageStr);
    parseMessage(topicStr, messageStr);
}

void MqttClient::parseMessage(const QString &topic, const QString &message)
{
    // 处理警报主题
    if (topic.startsWith("home/alarm/")) {
        qDebug() << "[MqttClient] 收到警报消息，主题:" << topic;
        
        // 解析JSON
        QJsonParseError error;
        QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8(), &error);
        QJsonObject alarmData;
        
        if (error.error == QJsonParseError::NoError && doc.isObject()) {
            alarmData = doc.object();
        } else {
            // 如果不是JSON，创建简单对象
            alarmData["message"] = message;
            alarmData["level"] = 1;
        }
        
        // 添加主题信息
        alarmData["topic"] = topic;
        
        // 根据主题类型发送不同信号
        if (topic == "home/alarm/gas_leak") {
            qDebug() << "[MqttClient] 气体泄漏警报！";
            emit gasLeakAlarmReceived(alarmData);
            emit alarmReceived("gas_leak", alarmData);
        } 
        else if (topic == "home/alarm/temperature") {
            qDebug() << "[MqttClient] 温度警报！";
            emit temperatureAlarmReceived(alarmData);
            emit alarmReceived("temperature", alarmData);
        } 
        else if (topic == "home/alarm/humidity") {
            qDebug() << "[MqttClient] 湿度警报！";
            emit humidityAlarmReceived(alarmData);
            emit alarmReceived("humidity", alarmData);
        }
        else if (topic == "home/alarm/smoke") {
            // 烟雾警报处理
            qDebug() << "[MqttClient] 烟雾警报！";
            
            // 解析消息
            QJsonParseError parseError;
            QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8(), &parseError);
            QJsonObject alarmData;
            
            if (parseError.error == QJsonParseError::NoError && doc.isObject()) {
                alarmData = doc.object();
            } else {
                // 如果不是JSON格式，创建默认警报数据
                alarmData["message"] = "检测到烟雾！";
                alarmData["level"] = 3;
                alarmData["smoke"] = "detected";
            }
            
            emit smokeAlarmReceived(alarmData);
            emit alarmReceived("smoke", alarmData);
        }
        else {
            return;
        }
        
        // 如果是警报主题，直接返回（已处理完毕）
        if (topic == "home/alarm/gas_leak" || 
            topic == "home/alarm/temperature" || 
            topic == "home/alarm/humidity" ||
            topic == "home/alarm/smoke") {
            return;
        }
    }
    
    // 解析JSON消息
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8(), &error);
    
    if (error.error != QJsonParseError::NoError) {
        qDebug() << "[MqttClient] 不是JSON格式，作为普通命令处理";
        // 如果不是JSON格式，作为普通命令处理
        emit commandReceived(message);
        return;
    }
    
    QJsonObject obj = doc.object();
    qDebug() << "[MqttClient] JSON解析成功:" << obj;
    
    // 根据主题类型处理消息
    if (topic.contains("sensor") || topic.contains("data")) {
        qDebug() << "[MqttClient] 识别为传感器数据，发送 sensorDataReceived 信号";
        emit sensorDataReceived(obj);
    } else if (topic.contains("control") || topic.contains("command")) {
        qDebug() << "[MqttClient] 识别为控制命令";
        if (obj.contains("device") && obj.contains("action")) {
            QString command = QString("%1_%2").arg(obj["device"].toString(), obj["action"].toString());
            emit commandReceived(command);
        }
    } else {
        qDebug() << "[MqttClient] 未知主题类型，作为普通命令处理";
        // 其他消息作为普通命令处理
        emit commandReceived(message);
    }
}

QJsonObject MqttClient::createSensorDataJson(double temp, double hum, double smoke, double gas)
{
    QJsonObject data;
    data["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    data["temperature"] = temp;
    data["humidity"] = hum;
    data["smoke"] = smoke;
    data["gas"] = gas;
    data["device_id"] = m_clientId;
    
    return data;
}
