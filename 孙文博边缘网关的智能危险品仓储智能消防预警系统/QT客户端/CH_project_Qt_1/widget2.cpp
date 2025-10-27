#include "widget2.h"
#include "ui_widget2.h"
#include "jdtmypushbutton.h"
#include "plotwindow.h"
#include <QTimer>
#include <QDateTime>
#include <QJsonParseError>

widget2::widget2(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::widget2)
    , mqttClient(nullptr)  // 初始化为nullptr，稍后通过setSharedMqttClient设置
    , open_alarm_light(false)  // 初始化为false状态
    , upload_alarm(false)  // 初始化为false状态
    , close_ventilation(false)  // 初始化为false状态
    , close_pipeline(false)  // 初始化为false状态
    , open_secondary_alarm(false)  // 初始化为false状态
    , open_fire_extinguisher(false)  // 初始化为false状态
    , open_tertiary_alarm(false)  // 初始化为false状态
    , open_tertiary_light(false)  // 初始化为false状态
    , open_alarm_vibration(false)  // 初始化为false状态
    , increase_fire_extinguisher(false)  // 初始化为false状态
{
    ui->setupUi(this);

    // 初始化所有shuButton开关
    shuButton11 = new JdtMyPushButton(this);
    shuButton11->setParent(this);
    shuButton11->setSwitchSize(60, 30);
    
    shuButton12 = new JdtMyPushButton(this);
    shuButton12->setParent(this);
    shuButton12->setSwitchSize(60, 30);
    
    shuButton21 = new JdtMyPushButton(this);
    shuButton21->setParent(this);
    shuButton21->setSwitchSize(60, 30);
    
    shuButton22 = new JdtMyPushButton(this);
    shuButton22->setParent(this);
    shuButton22->setSwitchSize(60, 30);
    
    shuButton23 = new JdtMyPushButton(this);
    shuButton23->setParent(this);
    shuButton23->setSwitchSize(60, 30);
    
    shuButton24 = new JdtMyPushButton(this);
    shuButton24->setParent(this);
    shuButton24->setSwitchSize(60, 30);
    
    shuButton31 = new JdtMyPushButton(this);
    shuButton31->setParent(this);
    shuButton31->setSwitchSize(60, 30);
    
    shuButton32 = new JdtMyPushButton(this);
    shuButton32->setParent(this);
    shuButton32->setSwitchSize(60, 30);
    
    shuButton33 = new JdtMyPushButton(this);
    shuButton33->setParent(this);
    shuButton33->setSwitchSize(60, 30);
    
    shuButton34 = new JdtMyPushButton(this);
    shuButton34->setParent(this);
    shuButton34->setSwitchSize(60, 30);
    

    // 使用QTimer确保UI完全初始化后再设置位置
    QTimer::singleShot(10, this, [this](){
        updateButtonPosition();
    });


    // 连接所有shuButton的信号
    connect(shuButton11,&JdtMyPushButton::clicked,this,[=](){
        // 注意：点击时位置标志还未改变，所以逻辑与标志相反
        // 如果当前在左边(Left_Pos_Flag=true)，点击后会向右移动，表示要开启
        if(shuButton11->Left_Pos_Flag){
            // 开关从左向右切换（开启状态）
            open_alarm_light = true;
            sendJsonCommand("open_alarm_light", true);
            
            // 立即显示本地操作反馈
            if (ui->listWidget_c21) {
                ui->listWidget_c21->addItem(QString("[%1] 警报灯已开启")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c21->scrollToBottom();
            }
        }
        // 如果当前在右边(Right_Pos_Flag=true)，点击后会向左移动，表示要关闭
        else if(shuButton11->Right_Pos_Flag){
            // 开关从右向左切换（关闭状态）
            open_alarm_light = false;
            sendJsonCommand("open_alarm_light", false);
            
            // 立即显示本地操作反馈
            if (ui->listWidget_c21) {
                ui->listWidget_c21->addItem(QString("[%1] 警报灯已关闭")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c21->scrollToBottom();
            }
        }
    });
    
    connect(shuButton12,&JdtMyPushButton::clicked,this,[=](){
        // 注意：点击时位置标志还未改变，所以逻辑与标志相反
        if(shuButton12->Left_Pos_Flag){
            // 开关从左向右切换（开启状态）
            upload_alarm = true;
            sendJsonCommand("upload_alarm", true);
            // 在listWidget_c21中显示提示
            if (ui->listWidget_c21) {
                ui->listWidget_c21->addItem(QString("[%1] 上传警报已开启")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c21->scrollToBottom();
            }
        }
        else if(shuButton12->Right_Pos_Flag){
            // 开关从右向左切换（关闭状态）
            upload_alarm = false;
            sendJsonCommand("upload_alarm", false);
            // 在listWidget_c21中显示提示
            if (ui->listWidget_c21) {
                ui->listWidget_c21->addItem(QString("[%1] 上传警报已关闭")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c21->scrollToBottom();
            }
        }
    });
    
    connect(shuButton21,&JdtMyPushButton::clicked,this,[=](){
        // 注意：点击时位置标志还未改变，所以逻辑与标志相反
        if(shuButton21->Left_Pos_Flag){
            // 开关从左向右切换（开启状态）
            close_ventilation = true;
            sendJsonCommand("close_ventilation", true);
            // 在listWidget_c22中显示提示
            if (ui->listWidget_c22) {
                ui->listWidget_c22->addItem(QString("[%1] 关闭通风已开启")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c22->scrollToBottom();
            }
        }
        else if(shuButton21->Right_Pos_Flag){
            // 开关从右向左切换（关闭状态）
            close_ventilation = false;
            sendJsonCommand("close_ventilation", false);
            // 在listWidget_c22中显示提示
            if (ui->listWidget_c22) {
                ui->listWidget_c22->addItem(QString("[%1] 关闭通风已关闭")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c22->scrollToBottom();
            }
        }
    });
    
    connect(shuButton22,&JdtMyPushButton::clicked,this,[=](){
        // 注意：点击时位置标志还未改变，所以逻辑与标志相反
        if(shuButton22->Left_Pos_Flag){
            // 开关从左向右切换（开启状态）- 关闭输送管道
            close_pipeline = true;
            sendJsonCommand("close_pipeline", true);
            // 在listWidget_c22中显示提示
            if (ui->listWidget_c22) {
                ui->listWidget_c22->addItem(QString("[%1] 关闭输送管道已开启")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c22->scrollToBottom();
            }
        }
        else if(shuButton22->Right_Pos_Flag){
            // 开关从右向左切换（关闭状态）- 打开输送管道
            close_pipeline = false;
            sendJsonCommand("close_pipeline", false);
            // 在listWidget_c22中显示提示
            if (ui->listWidget_c22) {
                ui->listWidget_c22->addItem(QString("[%1] 关闭输送管道已关闭")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c22->scrollToBottom();
            }
        }
    });
    
    connect(shuButton23,&JdtMyPushButton::clicked,this,[=](){
        // 注意：点击时位置标志还未改变，所以逻辑与标志相反
        if(shuButton23->Left_Pos_Flag){
            // 开关从左向右切换（开启状态）- 打开二级响应报警
            open_secondary_alarm = true;
            sendJsonCommand("open_secondary_alarm", true);
            // 在listWidget_c22中显示提示
            if (ui->listWidget_c22) {
                ui->listWidget_c22->addItem(QString("[%1] 二级响应报警已开启")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c22->scrollToBottom();
            }
        }
        else if(shuButton23->Right_Pos_Flag){
            // 开关从右向左切换（关闭状态）- 关闭二级响应报警
            open_secondary_alarm = false;
            sendJsonCommand("open_secondary_alarm", false);
            // 在listWidget_c22中显示提示
            if (ui->listWidget_c22) {
                ui->listWidget_c22->addItem(QString("[%1] 二级响应报警已关闭")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c22->scrollToBottom();
            }
        }
    });
    
    connect(shuButton24,&JdtMyPushButton::clicked,this,[=](){
        // 注意：点击时位置标志还未改变，所以逻辑与标志相反
        if(shuButton24->Left_Pos_Flag){
            // 开关从左向右切换（开启状态）- 打开灭火器
            open_fire_extinguisher = true;
            sendJsonCommand("open_fire_extinguisher", true);
            // 在listWidget_c22中显示提示
            if (ui->listWidget_c22) {
                ui->listWidget_c22->addItem(QString("[%1] 灭火器已开启")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c22->scrollToBottom();
            }
        }
        else if(shuButton24->Right_Pos_Flag){
            // 开关从右向左切换（关闭状态）- 关闭灭火器
            open_fire_extinguisher = false;
            sendJsonCommand("open_fire_extinguisher", false);
            // 在listWidget_c22中显示提示
            if (ui->listWidget_c22) {
                ui->listWidget_c22->addItem(QString("[%1] 灭火器已关闭")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c22->scrollToBottom();
            }
        }
    });
    
    connect(shuButton31,&JdtMyPushButton::clicked,this,[=](){
        // 注意：点击时位置标志还未改变，所以逻辑与标志相反
        if(shuButton31->Left_Pos_Flag){
            // 开关从左向右切换（开启状态）- 打开三级报警器
            open_tertiary_alarm = true;
            sendJsonCommand("open_tertiary_alarm", true);
            // 在listWidget_c23中显示提示
            if (ui->listWidget_c23) {
                ui->listWidget_c23->addItem(QString("[%1] 三级报警器已开启")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c23->scrollToBottom();
            }
        }
        else if(shuButton31->Right_Pos_Flag){
            // 开关从右向左切换（关闭状态）- 关闭三级报警器
            open_tertiary_alarm = false;
            sendJsonCommand("open_tertiary_alarm", false);
            // 在listWidget_c23中显示提示
            if (ui->listWidget_c23) {
                ui->listWidget_c23->addItem(QString("[%1] 三级报警器已关闭")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c23->scrollToBottom();
            }
        }
    });
    
    connect(shuButton32,&JdtMyPushButton::clicked,this,[=](){
        // 注意：点击时位置标志还未改变，所以逻辑与标志相反
        if(shuButton32->Left_Pos_Flag){
            // 开关从左向右切换（开启状态）- 打开三级报警灯
            open_tertiary_light = true;
            sendJsonCommand("open_tertiary_light", true);
            // 在listWidget_c23中显示提示
            if (ui->listWidget_c23) {
                ui->listWidget_c23->addItem(QString("[%1] 三级报警灯已开启")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c23->scrollToBottom();
            }
        }
        else if(shuButton32->Right_Pos_Flag){
            // 开关从右向左切换（关闭状态）- 关闭三级报警灯
            open_tertiary_light = false;
            sendJsonCommand("open_tertiary_light", false);
            // 在listWidget_c23中显示提示
            if (ui->listWidget_c23) {
                ui->listWidget_c23->addItem(QString("[%1] 三级报警灯已关闭")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c23->scrollToBottom();
            }
        }
    });
    
    connect(shuButton33,&JdtMyPushButton::clicked,this,[=](){
        // 注意：点击时位置标志还未改变，所以逻辑与标志相反
        if(shuButton33->Left_Pos_Flag){
            // 开关从左向右切换（开启状态）- 打开警报震动
            open_alarm_vibration = true;
            sendJsonCommand("open_alarm_vibration", true);
            // 在listWidget_c23中显示提示
            if (ui->listWidget_c23) {
                ui->listWidget_c23->addItem(QString("[%1] 警报震动已开启")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c23->scrollToBottom();
            }
        }
        else if(shuButton33->Right_Pos_Flag){
            // 开关从右向左切换（关闭状态）- 关闭警报震动
            open_alarm_vibration = false;
            sendJsonCommand("open_alarm_vibration", false);
            // 在listWidget_c23中显示提示
            if (ui->listWidget_c23) {
                ui->listWidget_c23->addItem(QString("[%1] 警报震动已关闭")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c23->scrollToBottom();
            }
        }
    });
    
    connect(shuButton34,&JdtMyPushButton::clicked,this,[=](){
        // 注意：点击时位置标志还未改变，所以逻辑与标志相反
        if(shuButton34->Left_Pos_Flag){
            // 开关从左向右切换（开启状态）- 加大灭火器
            increase_fire_extinguisher = true;
            sendJsonCommand("increase_fire_extinguisher", true);
            // 在listWidget_c23中显示提示
            if (ui->listWidget_c23) {
                ui->listWidget_c23->addItem(QString("[%1] 灭火器已加大")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c23->scrollToBottom();
            }
        }
        else if(shuButton34->Right_Pos_Flag){
            // 开关从右向左切换（关闭状态）- 减小灭火器
            increase_fire_extinguisher = false;
            sendJsonCommand("increase_fire_extinguisher", false);
            // 在listWidget_c23中显示提示
            if (ui->listWidget_c23) {
                ui->listWidget_c23->addItem(QString("[%1] 灭火器已恢复正常")
                    .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
                ui->listWidget_c23->scrollToBottom();
            }
        }
    });



}

void widget2::updateButtonPosition()
{
    // 更新shuButton11位置 (对应pushButton_c311)
    if (ui && ui->pushButton_c311 && shuButton11) {
        QPoint globalPos = ui->pushButton_c311->mapTo(this, QPoint(0, 0));
        shuButton11->move(globalPos.x()+130, globalPos.y()-6);
    }
    
    // 更新shuButton12位置 (对应pushButton_c312)
    if (ui && ui->pushButton_c312 && shuButton12) {
        QPoint globalPos = ui->pushButton_c312->mapTo(this, QPoint(0, 0));
        shuButton12->move(globalPos.x()+130, globalPos.y()-6);
    }
    
    // 更新shuButton21位置 (对应pushButton_c321)
    if (ui && ui->pushButton_c321 && shuButton21) {
        QPoint globalPos = ui->pushButton_c321->mapTo(this, QPoint(0, 0));
        shuButton21->move(globalPos.x()+130, globalPos.y()-6);
    }
    
    // 更新shuButton22位置 (对应pushButton_c322)
    if (ui && ui->pushButton_c322 && shuButton22) {
        QPoint globalPos = ui->pushButton_c322->mapTo(this, QPoint(0, 0));
        shuButton22->move(globalPos.x()+130, globalPos.y()-6);
    }
    
    // 更新shuButton23位置 (对应pushButton_c323)
    if (ui && ui->pushButton_c323 && shuButton23) {
        QPoint globalPos = ui->pushButton_c323->mapTo(this, QPoint(0, 0));
        shuButton23->move(globalPos.x()+130, globalPos.y()-6);
    }
    
    // 更新shuButton24位置 (对应pushButton_c324)
    if (ui && ui->pushButton_c324 && shuButton24) {
        QPoint globalPos = ui->pushButton_c324->mapTo(this, QPoint(0, 0));
        shuButton24->move(globalPos.x()+130, globalPos.y()-6);
    }
    
    // 更新shuButton31位置 (对应pushButton_c331)
    if (ui && ui->pushButton_c331 && shuButton31) {
        QPoint globalPos = ui->pushButton_c331->mapTo(this, QPoint(0, 0));
        shuButton31->move(globalPos.x()+130, globalPos.y()-6);
    }
    
    // 更新shuButton32位置 (对应pushButton_c332)
    if (ui && ui->pushButton_c332 && shuButton32) {
        QPoint globalPos = ui->pushButton_c332->mapTo(this, QPoint(0, 0));
        shuButton32->move(globalPos.x()+130, globalPos.y()-6);
    }
    
    // 更新shuButton33位置 (对应pushButton_c333)
    if (ui && ui->pushButton_c333 && shuButton33) {
        QPoint globalPos = ui->pushButton_c333->mapTo(this, QPoint(0, 0));
        shuButton33->move(globalPos.x()+130, globalPos.y()-6);
    }
    
    // 更新shuButton34位置 (对应pushButton_c334)
    if (ui && ui->pushButton_c334 && shuButton34) {
        QPoint globalPos = ui->pushButton_c334->mapTo(this, QPoint(0, 0));
        shuButton34->move(globalPos.x()+130, globalPos.y()-6);
    }
}

void widget2::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);  // 调用父类的resizeEvent
    updateButtonPosition();
}


void widget2::sendJsonCommand(const QString& key, bool value)
{
    // 创建JSON对象
    QJsonObject jsonObj;
    jsonObj[key] = value;
    
    // 转换为JSON文档
    QJsonDocument jsonDoc(jsonObj);
    QString jsonString = jsonDoc.toJson(QJsonDocument::Compact);
    
    // 输出到控制台
    qDebug() << "发送JSON命令:" << jsonString;
    
    // 通过MQTT发送到 "home/control/command" 主题
    if (mqttClient && mqttClient->isConnected()) {
        mqttClient->publish("home/control/command", jsonObj);
        qDebug() << "已通过MQTT发送到主题: home/control/command";
    } else {
        qDebug() << "MQTT客户端未连接，无法发送命令。请先在主界面连接MQTT服务器。";
    }
}

// 🔥 处理所有控制命令并自动同步UI开关状态
void widget2::handleControlCommands(const QJsonObject &obj)
{
    qDebug() << "========================================";
    qDebug() << "🎮 处理控制命令 - 多端同步";
    qDebug() << "JSON内容:" << obj;
    
    // 🔥 一级响应 - 警报灯
    if (obj.contains("open_alarm_light")) {
        bool value = obj["open_alarm_light"].toBool();
        qDebug() << "  ├─ open_alarm_light:" << value;
        
        // 更新内部状态
        open_alarm_light = value;
        
        // 🔥 自动同步UI开关
        if (shuButton11) {
            if (value) {
                shuButton11->setRight();  // 开启
            } else {
                shuButton11->setLeft();   // 关闭
            }
        }
        
        // 显示状态
        if (ui->listWidget_c21) {
            ui->listWidget_c21->addItem(QString("[%1] 🔔 警报灯%2 (多端同步)")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                .arg(value ? "已开启" : "已关闭"));
            ui->listWidget_c21->scrollToBottom();
        }
    }
    
    // 🔥 一级响应 - 上传警报
    if (obj.contains("upload_alarm")) {
        bool value = obj["upload_alarm"].toBool();
        qDebug() << "  ├─ upload_alarm:" << value;
        
        upload_alarm = value;
        
        if (shuButton12) {
            if (value) {
                shuButton12->setRight();
            } else {
                shuButton12->setLeft();
            }
        }
        
        if (ui->listWidget_c21) {
            ui->listWidget_c21->addItem(QString("[%1] 📤 上传警报%2 (多端同步)")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                .arg(value ? "已开启" : "已关闭"));
            ui->listWidget_c21->scrollToBottom();
        }
    }
    
    // 🔥 二级响应 - 关闭通风
    if (obj.contains("close_ventilation")) {
        bool value = obj["close_ventilation"].toBool();
        qDebug() << "  ├─ close_ventilation:" << value;
        
        close_ventilation = value;
        
        if (shuButton21) {
            if (value) {
                shuButton21->setRight();
            } else {
                shuButton21->setLeft();
            }
        }
        
        if (ui->listWidget_c22) {
            ui->listWidget_c22->addItem(QString("[%1] 🌬️ 关闭通风%2 (多端同步)")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                .arg(value ? "已开启" : "已关闭"));
            ui->listWidget_c22->scrollToBottom();
        }
    }
    
    // 🔥 二级响应 - 关闭输送管道
    if (obj.contains("close_pipeline")) {
        bool value = obj["close_pipeline"].toBool();
        qDebug() << "  ├─ close_pipeline:" << value;
        
        close_pipeline = value;
        
        if (shuButton22) {
            if (value) {
                shuButton22->setRight();
            } else {
                shuButton22->setLeft();
            }
        }
        
        if (ui->listWidget_c22) {
            ui->listWidget_c22->addItem(QString("[%1] 🔧 关闭输送管道%2 (多端同步)")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                .arg(value ? "已开启" : "已关闭"));
            ui->listWidget_c22->scrollToBottom();
        }
    }
    
    // 🔥 二级响应 - 打开二级报警
    if (obj.contains("open_secondary_alarm")) {
        bool value = obj["open_secondary_alarm"].toBool();
        qDebug() << "  ├─ open_secondary_alarm:" << value;
        
        open_secondary_alarm = value;
        
        if (shuButton23) {
            if (value) {
                shuButton23->setRight();
            } else {
                shuButton23->setLeft();
            }
        }
        
        if (ui->listWidget_c22) {
            ui->listWidget_c22->addItem(QString("[%1] 🚨 二级响应报警%2 (多端同步)")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                .arg(value ? "已开启" : "已关闭"));
            ui->listWidget_c22->scrollToBottom();
        }
    }
    
    // 🔥 二级响应 - 打开灭火器
    if (obj.contains("open_fire_extinguisher")) {
        bool value = obj["open_fire_extinguisher"].toBool();
        qDebug() << "  ├─ open_fire_extinguisher:" << value;
        
        open_fire_extinguisher = value;
        
        if (shuButton24) {
            if (value) {
                shuButton24->setRight();
            } else {
                shuButton24->setLeft();
            }
        }
        
        if (ui->listWidget_c22) {
            ui->listWidget_c22->addItem(QString("[%1] 🧯 灭火器%2 (多端同步)")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                .arg(value ? "已开启" : "已关闭"));
            ui->listWidget_c22->scrollToBottom();
        }
    }
    
    // 🔥 三级响应 - 打开三级报警器
    if (obj.contains("open_tertiary_alarm")) {
        bool value = obj["open_tertiary_alarm"].toBool();
        qDebug() << "  ├─ open_tertiary_alarm:" << value;
        
        open_tertiary_alarm = value;
        
        if (shuButton31) {
            if (value) {
                shuButton31->setRight();
            } else {
                shuButton31->setLeft();
            }
        }
        
        if (ui->listWidget_c23) {
            ui->listWidget_c23->addItem(QString("[%1] 🔔 三级报警器%2 (多端同步)")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                .arg(value ? "已开启" : "已关闭"));
            ui->listWidget_c23->scrollToBottom();
        }
    }
    
    // 🔥 三级响应 - 打开三级报警灯
    if (obj.contains("open_tertiary_light")) {
        bool value = obj["open_tertiary_light"].toBool();
        qDebug() << "  ├─ open_tertiary_light:" << value;
        
        open_tertiary_light = value;
        
        if (shuButton32) {
            if (value) {
                shuButton32->setRight();
            } else {
                shuButton32->setLeft();
            }
        }
        
        if (ui->listWidget_c23) {
            ui->listWidget_c23->addItem(QString("[%1] 💡 三级报警灯%2 (多端同步)")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                .arg(value ? "已开启" : "已关闭"));
            ui->listWidget_c23->scrollToBottom();
        }
    }
    
    // 🔥 三级响应 - 打开警报震动
    if (obj.contains("open_alarm_vibration")) {
        bool value = obj["open_alarm_vibration"].toBool();
        qDebug() << "  ├─ open_alarm_vibration:" << value;
        
        open_alarm_vibration = value;
        
        if (shuButton33) {
            if (value) {
                shuButton33->setRight();
            } else {
                shuButton33->setLeft();
            }
        }
        
        if (ui->listWidget_c23) {
            ui->listWidget_c23->addItem(QString("[%1] 📳 警报震动%2 (多端同步)")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                .arg(value ? "已开启" : "已关闭"));
            ui->listWidget_c23->scrollToBottom();
        }
    }
    
    // 🔥 三级响应 - 加大灭火器
    if (obj.contains("increase_fire_extinguisher")) {
        bool value = obj["increase_fire_extinguisher"].toBool();
        qDebug() << "  └─ increase_fire_extinguisher:" << value;
        
        increase_fire_extinguisher = value;
        
        if (shuButton34) {
            if (value) {
                shuButton34->setRight();
            } else {
                shuButton34->setLeft();
            }
        }
        
        if (ui->listWidget_c23) {
            ui->listWidget_c23->addItem(QString("[%1] 🔥 灭火器%2 (多端同步)")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
                .arg(value ? "已加大" : "恢复正常"));
            ui->listWidget_c23->scrollToBottom();
        }
    }
    
    qDebug() << "✅ 控制命令处理完成！";
    qDebug() << "========================================";
}

// 烟雾警报消息显示（保持原有功能）
void widget2::showSmokeAlarmMessage(const QString& message)
{
    if (ui->listWidget_c21) {
        ui->listWidget_c21->addItem(message);
        ui->listWidget_c21->scrollToBottom();
    }
}

// 气体警报消息显示 -> listWidget_c21
void widget2::showGasAlarmMessage(const QString& message)
{
    if (ui->listWidget_c21) {
        ui->listWidget_c21->addItem(message);
        ui->listWidget_c21->scrollToBottom();
        qDebug() << "[widget2] 气体警报已添加到listWidget_c21:" << message;
    }
}

// 湿度警报消息显示 -> listWidget_c22
void widget2::showHumidityAlarmMessage(const QString& message)
{
    if (ui->listWidget_c22) {
        ui->listWidget_c22->addItem(message);
        ui->listWidget_c22->scrollToBottom();
        qDebug() << "[widget2] 湿度警报已添加到listWidget_c22:" << message;
    }
}

// 温度警报消息显示 -> listWidget_c23
void widget2::showTemperatureAlarmMessage(const QString& message)
{
    if (ui->listWidget_c23) {
        ui->listWidget_c23->addItem(message);
        ui->listWidget_c23->scrollToBottom();
        qDebug() << "[widget2] 温度警报已添加到listWidget_c23:" << message;
    }
}

void widget2::setSharedMqttClient(MqttClient* client)
{
    // 如果已经有旧的客户端，先断开所有连接，防止重复连接
    if (mqttClient) {
        disconnect(mqttClient, nullptr, this, nullptr);
    }
    
    mqttClient = client;
    
    if (mqttClient) {
        // Lambda表达式不能使用Qt::UniqueConnection，但我们已经在上面断开了旧连接
        connect(mqttClient, &MqttClient::connected, this, [this](){
            qDebug() << "Widget2: MQTT已连接";
        });
        
        connect(mqttClient, &MqttClient::disconnected, this, [this](){
            qDebug() << "Widget2: MQTT已断开连接";
        });
        
        // 连接MQTT消息接收信号（成员函数可以使用Qt::UniqueConnection）
        connect(mqttClient, &MqttClient::messageReceived, this, &widget2::onMqttMessageReceived, Qt::UniqueConnection);
        connect(mqttClient, &MqttClient::commandReceived, this, &widget2::onMqttCommandReceived, Qt::UniqueConnection);
        
        qDebug() << "Widget2: 已设置共享MQTT客户端";
    }
}

widget2::~widget2()
{
    delete ui;
}

void widget2::on_pushButton_c311_clicked()
{

}

// MQTT消息接收处理函数
void widget2::onMqttMessageReceived(const QString &topic, const QString &message)
{
    qDebug() << "Widget2收到MQTT消息 - 主题:" << topic << "内容:" << message;
    
    // 解析JSON消息
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(message.toUtf8(), &error);
    
    if (error.error == QJsonParseError::NoError && doc.isObject()) {
        QJsonObject obj = doc.object();
        
        // 🔥 如果是控制命令主题，处理所有控制命令
        if (topic == "home/control/command" || topic.contains("control")) {
            qDebug() << "🎮 收到控制命令主题的消息，开始处理多端同步...";
            handleControlCommands(obj);
            return;  // 处理完控制命令后直接返回
        }
    }
}

void widget2::onMqttCommandReceived(const QString &command)
{
    qDebug() << "Widget2收到MQTT命令:" << command;
    
    // 过滤烟雾警报消息（烟雾警报已在 listWidget_c21 中显示，不需要在 listWidget_c22 中重复显示）
    if (command.contains("\"smoke\"") || command.contains("smoke")) {
        qDebug() << "Widget2: 跳过烟雾警报消息显示（已在 listWidget_c21 中处理）";
        return;
    }
    
    // 处理简单文本命令
    if (command.contains("alarm_light_on")) {
        open_alarm_light = true;
        if (shuButton11) {
            shuButton11->setRight();
        }
        if (ui->listWidget_c21) {
            ui->listWidget_c21->addItem(QString("[%1] 警报灯已开启")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
            ui->listWidget_c21->scrollToBottom();
        }
    } else if (command.contains("alarm_light_off")) {
        open_alarm_light = false;
        if (shuButton11) {
            shuButton11->setLeft();
        }
        if (ui->listWidget_c21) {
            ui->listWidget_c21->addItem(QString("[%1] 警报灯已关闭")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
            ui->listWidget_c21->scrollToBottom();
        }
    } else if (command.contains("upload_alarm_on")) {
        upload_alarm = true;
        if (shuButton12) {
            shuButton12->setRight();
        }
        if (ui->listWidget_c21) {
            ui->listWidget_c21->addItem(QString("[%1] 上传警报已开启")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
            ui->listWidget_c21->scrollToBottom();
        }
    } else if (command.contains("upload_alarm_off")) {
        upload_alarm = false;
        if (shuButton12) {
            shuButton12->setLeft();
        }
        if (ui->listWidget_c21) {
            ui->listWidget_c21->addItem(QString("[%1] 上传警报已关闭")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
            ui->listWidget_c21->scrollToBottom();
        }
    } else if (command.contains("close_ventilation_on")) {
        close_ventilation = true;
        if (shuButton21) {
            shuButton21->setRight();
        }
        if (ui->listWidget_c22) {
            ui->listWidget_c22->addItem(QString("[%1] 关闭通风已开启")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
            ui->listWidget_c22->scrollToBottom();
        }
        return; // 避免执行下面的通用命令显示
    } else if (command.contains("close_ventilation_off")) {
        close_ventilation = false;
        if (shuButton21) {
            shuButton21->setLeft();
        }
        if (ui->listWidget_c22) {
            ui->listWidget_c22->addItem(QString("[%1] 关闭通风已关闭")
                .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
            ui->listWidget_c22->scrollToBottom();
        }
        return; // 避免执行下面的通用命令显示
    }
    
    // 添加命令到显示列表
    if (ui->listWidget_c22) {
        ui->listWidget_c22->addItem(QString("[%1] 收到命令: %2")
            .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
            .arg(command));
        ui->listWidget_c22->scrollToBottom();
    }
}

