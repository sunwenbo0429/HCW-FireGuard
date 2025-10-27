#include "widget.h"
#include "ui_widget.h"
#include <QMessageBox>
#include <QJsonDocument>
#include <QJsonObject>// 包含 JSON 头文件

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
        q_client= new QMqttClient();
        q_client->setHostname("broker.hivemq.com");
        q_client->setPort(1883);
        q_client->setUsername("admin");
        q_client->setPassword("admin");
        connect(q_client,&QMqttClient::connected,this,&Widget::onConnect);
        connect(q_client, &QMqttClient::disconnected, this, &Widget::disConnect);
        //connect(q_client, &QMqttClient::messageReceived, this, &Widget::onMessageReceived);
        //q_client->connectToHost();
        QString buttonStyle = "QPushButton {"
                              "background-color: #4a90e2;"  // 主色调：蓝色
                              "color: white;"                // 文字颜色
                              "border-radius: 8px;"          // 圆角
                              "padding: 8px 16px;"           // 内边距
                              "font-size: 14px;"             // 字体大小
                              "font-weight: 500;"            // 字体粗细
                              "border: none;"                // 无边框
                              "}"
                              "QPushButton:hover {"          // 悬停效果
                              "background-color: #5b9def;"
                              "transform: translateY(-2px);" // 轻微上浮
                              "box-shadow: 0 4px 8px rgba(0, 0, 0, 0.1);"
                              "}"
                              "QPushButton:pressed {"        // 点击效果
                              "background-color: #3a80d2;"
                              "transform: translateY(0);"    // 恢复原位
                              "box-shadow: none;"
                              "}"
                              "QPushButton:disabled {"       // 禁用状态
                              "background-color: #cccccc;"
                              "color: #666666;"
                              "}"
                              ;

        // 为不同功能的按钮设置不同颜色
        QString sub = buttonStyle;
        QString btn = buttonStyle.replace("#4a90e2", "#5cb85c")  // 控制按钮用绿色
                                            .replace("#5b9def", "#6cc66c")
                                            .replace("#3a80d2", "#4cae4c");

        QString bao_btn = buttonStyle.replace("#4a90e2", "#d9534f")  // 报警按钮用红色
                                            .replace("#5b9def", "#e9635f")
                                            .replace("#3a80d2", "#c9433f");

        // 应用样式到各个按钮
        ui->subButton->setStyleSheet(sub);
        ui->subButton_2->setStyleSheet(sub);

        ui->fanonButton->setStyleSheet(btn);
        ui->fanoffButton->setStyleSheet(btn);
        ui->ledonButton->setStyleSheet(btn);
        ui->ledoffButton->setStyleSheet(btn);
        ui->motonButton->setStyleSheet(btn);
        ui->motoffButton->setStyleSheet(btn);

        ui->beeponButton->setStyleSheet(btn);
        ui->beepoffButton->setStyleSheet(btn);

        // 连接/断开服务器按钮特殊样式（紫色）
        QString connectButtonStyle = buttonStyle.replace("#4a90e2", "#7b68ee")
                                               .replace("#5b9def", "#8a78fe")
                                               .replace("#3a80d2", "#6b58de");
        ui->connectButton->setStyleSheet(connectButtonStyle);

        // 温湿度显示区域美化
        ui->temlabel->setStyleSheet("background-color: rgba(255, 255, 255, 0.8);"
                                     "border-radius: 6px;"
                                     "padding: 8px;"
                                     "font-size: 16px;");
        ui->humlabel->setStyleSheet("background-color: rgba(255, 255, 255, 0.8);"
                                     "border-radius: 6px;"
                                     "padding: 8px;"
                                     "font-size: 16px;");
        QString textEditStyle = "QTextEdit {"
                                "background-color: rgba(255, 255, 255, 0.8);"  // 半透明白色背景，和整体风格协调
                                "border: 1px solid #cccccc;"                 // 灰色边框
                                "border-radius: 6px;"                        // 圆角
                                "padding: 8px;"                              // 内边距
                                "font-size: 20px;"                           // 字体大小
                                "color: #333333;"                            // 文字颜色
                                "line-height: 1.6;"                          // 行高，让文本更易读
                                "}"
                                "QTextEdit:focus {"                          // 焦点样式
                                "border: 1px solid #4a90e2;"                 // 蓝色边框
                                "outline: none;"                             // 去掉默认焦点外框
                                "}"
                                "QTextEdit::placeholder {"                  // 占位符文本样式（如果设置了）
                                "color: #999999;"
                                "}"
                                ;
        // 假设你有个 QTextEdit 控件叫 ui->infoTextEdit
        ui->temEdit->setStyleSheet(textEditStyle);
        // 可设置占位符提示，比如还没采集数据时的提示
        ui->temEdit->setPlaceholderText("等待采集环境信息...");
        ui->humEdit->setStyleSheet(textEditStyle);
        // 可设置占位符提示，比如还没采集数据时的提示
        ui->humEdit->setPlaceholderText("等待采集环境信息...");

}

Widget::~Widget()
{
    delete ui;
}
//连接服务器成功后的函数
void Widget::onConnect()
{
    qDebug() << "ccss";
    QMessageBox::information(this,"连接提示","连接成功");
     connect(q_client, &QMqttClient::messageReceived, this, &Widget::onMessageReceived);
    // 订阅主题（例如订阅"WinToLinux"，QoS等级为1）
        //QMqttTopicFilter topic("WinToLinu"); // 要订阅的主题
        //auto subscription = q_client->subscribe(topic, 1); // QoS=1

        //if (!subscription) {
            //qDebug() << "订阅主题失败！";
            //return;
        //}

    //qDebug() << "Connected to MQTT Broker";
   // QString message ="Hello MQTT!";
    //q_client->publish(QMqttTopicName("WinToLinux"),QByteArray("{\"test\":18}"),1,false);

}
//断开连接的函数
void Widget::disConnect()
{
    QMessageBox::information(this,"断开提示","断开成功");
}

// 接收MQTT消息的槽函数
void Widget::onMessageReceived(const QByteArray &message, const QMqttTopicName &topic)
{
    // 解析 JSON 格式的消息
        QString jsonStr = QString::fromUtf8(message);
        // 2. 解析 JSON（用 QString 转 QByteArray 传给 fromJson）
        QJsonDocument doc = QJsonDocument::fromJson(jsonStr.toUtf8());
        if (doc.isNull()) {
            qDebug() << "消息格式不是有效的 JSON";
            return;
        }
        QJsonObject obj = doc.object();

        // 处理温度主题
        if (topic.name() == "TEM") {
            // 提取 "temp" 字段的值（假设键是 "temp"，根据实际消息调整）
            double tempValue = obj["tem"].toDouble();
            // 转换为字符串并显示（保留两位小数）
            ui->temEdit->setText(QString::number(tempValue, 'f', 2));
        }
        // 处理湿度主题
        else if (topic.name() == "HUM") {
            // 提取 "hum" 字段的值（键是 "hum"，与消息中的键对应）
            double humValue = obj["hum"].toDouble();
            // 转换为字符串并显示（保留两位小数）
            ui->humEdit->setText(QString::number(humValue, 'f', 2));
        }



    /*if(topic.name()==QString("TEM"))
    {ui->temEdit->setText();}
    else if(topic.name()==QString("HUM"))
    {
        ui->humEdit->setText(str);
    }
    qDebug()  << str;*/

    // 可以在这里将消息显示到UI（例如QTextEdit）
    // ui->textEdit->append("主题: " + topic.name() + " 消息: " + message);
}

//连接mqtt服务器
void Widget::on_connectButton_clicked()
{
    if(q_client->state() != QMqttClient::Connected)
    {
        q_client->connectToHost();
    }
    if(q_client->state() == QMqttClient::Connected)
    {
        q_client->disconnectFromHost();
    }
}
//订阅温湿度数据对应的主题
void Widget::on_subButton_clicked()
{
    QString tem = "TEM";
    q_client->subscribe(tem);
    QString hum = "HUM";
    q_client->subscribe(hum);
    QString msg = "TEMON";
    QByteArray ba;
    ba.append(msg);
    q_client->publish(QString("aaa"),ba);
}

//void Widget::on_pubButton_clicked()
//{
 //   q_client->publish(ui->pubTopicEdid->text(),ui->mesEdit->text());
//}
//开启风扇
void Widget::on_fanonButton_clicked()
{
    QString msg = "FANON";
    QByteArray ba;
    ba.append(msg);
    q_client->publish(QString("aaa"),ba);
}
//关闭风扇
void Widget::on_fanoffButton_clicked()
{
    QString msg = "FANOFF";
    QByteArray ba;
    ba.append(msg);
    q_client->publish(QString("aaa"),ba);
}
//开启蜂鸣器
void Widget::on_beeponButton_clicked()
{
    QString msg = "BEEPON";
    QByteArray ba;
    ba.append(msg);
    q_client->publish(QString("aaa"),ba);
}
//关闭蜂鸣器
void Widget::on_beepoffButton_clicked()
{
    QString msg = "BEEPOFF";
    QByteArray ba;
    ba.append(msg);
    q_client->publish(QString("aaa"),ba);
}
//开启LED
void Widget::on_ledonButton_clicked()
{
    QString msg = "LEDON";
    QByteArray ba;
    ba.append(msg);
    q_client->publish(QString("aaa"),ba);
}
//关闭LED
void Widget::on_ledoffButton_clicked()
{
    QString msg = "LEDOFF";
    QByteArray ba;
    ba.append(msg);
    q_client->publish(QString("aaa"),ba);
}
//开启马达

void Widget::on_motonButton_clicked()
{
    QString msg = "MOTON";
    QByteArray ba;
    ba.append(msg);
    q_client->publish(QString("aaa"),ba);
}
//关闭马达
void Widget::on_motoffButton_clicked()
{
    QString msg = "MOTOFF";
    QByteArray ba;
    ba.append(msg);
    q_client->publish(QString("aaa"),ba);
}


//关闭温湿度采集
void Widget::on_subButton_2_clicked()
{
    QString msg = "TEMOFF";
    QByteArray ba;
    ba.append(msg);
    q_client->publish(QString("aaa"),ba);
}
