#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QTextEdit>
#include <QMessageBox>
#include <QTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QtMqtt/QMqttClient>
#include <QDateTime>

class MqttTestWidget : public QWidget
{
    Q_OBJECT

public:
    MqttTestWidget(QWidget *parent = nullptr) : QWidget(parent)
    {
        setupUI();
        setupMqtt();
    }

private slots:
    void connectToServer()
    {
        if (m_client->state() == QMqttClient::Connected) {
            m_client->disconnectFromHost();
            return;
        }

        // 设置服务器信息
        m_client->setHostname(m_serverEdit->text());
        m_client->setPort(m_portEdit->text().toInt());
        m_client->setUsername(m_usernameEdit->text());
        m_client->setPassword(m_passwordEdit->text());

        m_client->connectToHost();
    }

    void sendTestData()
    {
        if (m_client->state() != QMqttClient::Connected) {
            QMessageBox::warning(this, "错误", "MQTT未连接");
            return;
        }

        // 生成测试数据
        QJsonObject data;
        data["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
        data["temperature"] = 25.5 + (rand() % 100) / 10.0;
        data["humidity"] = 60.0 + (rand() % 200) / 10.0;
        data["smoke"] = (rand() % 50) / 10.0;
        data["gas"] = (rand() % 30) / 10.0;
        data["device_id"] = "QtTestDevice";

        QJsonDocument doc(data);
        QString topic = "home/sensor/data";
        
        auto result = m_client->publish(topic, doc.toJson(QJsonDocument::Compact));
        if (result == -1) {
            m_logEdit->append("❌ 发送失败");
        } else {
            m_logEdit->append(QString("✅ 发送数据到 %1: %2").arg(topic, doc.toJson(QJsonDocument::Compact)));
        }
    }

    void onStateChanged(QMqttClient::ClientState state)
    {
        QString stateText;
        switch (state) {
        case QMqttClient::Disconnected:
            stateText = "已断开";
            m_connectBtn->setText("连接");
            m_sendBtn->setEnabled(false);
            break;
        case QMqttClient::Connecting:
            stateText = "连接中...";
            m_connectBtn->setText("连接中...");
            m_sendBtn->setEnabled(false);
            break;
        case QMqttClient::Connected:
            stateText = "已连接";
            m_connectBtn->setText("断开");
            m_sendBtn->setEnabled(true);
            subscribeToTopics();
            break;
        }
        m_statusLabel->setText(QString("状态: %1").arg(stateText));
        m_logEdit->append(QString("🔄 连接状态: %1").arg(stateText));
    }

    void onMessageReceived(const QByteArray &message, const QMqttTopicName &topic)
    {
        QString msg = QString::fromUtf8(message);
        m_logEdit->append(QString("📨 收到消息 [%1]: %2").arg(topic.name(), msg));
        
        // 尝试解析JSON
        QJsonParseError error;
        QJsonDocument doc = QJsonDocument::fromJson(message, &error);
        if (error.error == QJsonParseError::NoError && doc.isObject()) {
            QJsonObject obj = doc.object();
            if (obj.contains("temperature")) {
                m_logEdit->append(QString("🌡️ 温度: %1°C").arg(obj["temperature"].toDouble()));
            }
            if (obj.contains("humidity")) {
                m_logEdit->append(QString("💧 湿度: %1%").arg(obj["humidity"].toDouble()));
            }
        }
    }

    void onErrorOccurred(QMqttClient::ClientError error)
    {
        QString errorText;
        switch (error) {
        case QMqttClient::NoError:
            return;
        case QMqttClient::InvalidProtocolVersion:
            errorText = "协议版本无效";
            break;
        case QMqttClient::IdRejected:
            errorText = "客户端ID被拒绝";
            break;
        case QMqttClient::ServerUnavailable:
            errorText = "服务器不可用";
            break;
        case QMqttClient::BadUsernameOrPassword:
            errorText = "用户名或密码错误";
            break;
        case QMqttClient::NotAuthorized:
            errorText = "未授权";
            break;
        case QMqttClient::TransportInvalid:
            errorText = "传输无效";
            break;
        case QMqttClient::ProtocolViolation:
            errorText = "协议违规";
            break;
        case QMqttClient::UnknownError:
        default:
            errorText = "未知错误";
            break;
        }
        m_logEdit->append(QString("❌ MQTT错误: %1").arg(errorText));
        QMessageBox::critical(this, "MQTT错误", errorText);
    }

private:
    void setupUI()
    {
        setWindowTitle("MQTT功能测试 - localhost:1883");
        setFixedSize(600, 500);

        QVBoxLayout *mainLayout = new QVBoxLayout(this);

        // 连接配置
        QHBoxLayout *configLayout = new QHBoxLayout;
        configLayout->addWidget(new QLabel("服务器:"));
        m_serverEdit = new QLineEdit("localhost");
        configLayout->addWidget(m_serverEdit);
        
        configLayout->addWidget(new QLabel("端口:"));
        m_portEdit = new QLineEdit("1883");
        m_portEdit->setMaximumWidth(60);
        configLayout->addWidget(m_portEdit);
        
        configLayout->addWidget(new QLabel("用户名:"));
        m_usernameEdit = new QLineEdit("MQTT1");
        configLayout->addWidget(m_usernameEdit);
        
        configLayout->addWidget(new QLabel("密码:"));
        m_passwordEdit = new QLineEdit("abc123");
        m_passwordEdit->setEchoMode(QLineEdit::Password);
        configLayout->addWidget(m_passwordEdit);

        mainLayout->addLayout(configLayout);

        // 控制按钮
        QHBoxLayout *buttonLayout = new QHBoxLayout;
        m_connectBtn = new QPushButton("连接");
        m_sendBtn = new QPushButton("发送测试数据");
        m_sendBtn->setEnabled(false);
        
        buttonLayout->addWidget(m_connectBtn);
        buttonLayout->addWidget(m_sendBtn);
        buttonLayout->addStretch();
        
        mainLayout->addLayout(buttonLayout);

        // 状态显示
        m_statusLabel = new QLabel("状态: 未连接");
        mainLayout->addWidget(m_statusLabel);

        // 日志显示
        mainLayout->addWidget(new QLabel("日志:"));
        m_logEdit = new QTextEdit;
        m_logEdit->setMaximumHeight(300);
        mainLayout->addWidget(m_logEdit);

        // 连接信号
        connect(m_connectBtn, &QPushButton::clicked, this, &MqttTestWidget::connectToServer);
        connect(m_sendBtn, &QPushButton::clicked, this, &MqttTestWidget::sendTestData);
    }

    void setupMqtt()
    {
        m_client = new QMqttClient(this);
        
        connect(m_client, &QMqttClient::stateChanged, this, &MqttTestWidget::onStateChanged);
        connect(m_client, &QMqttClient::messageReceived, this, &MqttTestWidget::onMessageReceived);
        connect(m_client, &QMqttClient::errorChanged, this, &MqttTestWidget::onErrorOccurred);
    }

    void subscribeToTopics()
    {
        QStringList topics = {"home/+/data", "test1", "test2", "linux"};
        
        for (const QString &topic : topics) {
            auto subscription = m_client->subscribe(topic);
            if (subscription) {
                m_logEdit->append(QString("📡 订阅主题: %1").arg(topic));
            } else {
                m_logEdit->append(QString("❌ 订阅失败: %1").arg(topic));
            }
        }
    }

private:
    QMqttClient *m_client;
    QLineEdit *m_serverEdit;
    QLineEdit *m_portEdit;
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QPushButton *m_connectBtn;
    QPushButton *m_sendBtn;
    QLabel *m_statusLabel;
    QTextEdit *m_logEdit;
};

#include "mqtt_test.moc"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    MqttTestWidget widget;
    widget.show();

    return app.exec();
}
