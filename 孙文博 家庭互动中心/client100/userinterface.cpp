#include "userinterface.h"
#include "ui_userinterface.h"
#include <QTimer>
#include <QMessageBox>  // Add this line
#include "form1.h"

// 用户界面的代码

Userinterface::Userinterface(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::Userinterface)
{
    ui->setupUi(this);
    this->setAcceptDrops(1);
    abs = new Abs(this);
    thread = new myThread(this);
    QObject::connect(thread,&myThread::sndDesk,this,&Userinterface::recvDesk);
    QObject::connect(thread,&myThread::threadstopped,ui->label_2,&QLabel::clear);
    QFile file(":/qrc/interface (1).qss");
         if(file.open(QFile::OpenModeFlag::ReadOnly)){
             this->setStyleSheet(file.readAll());
         }
}

Userinterface::~Userinterface()
{
    delete ui;
}

void Userinterface::setLoginInterface(QWidget *w)
{
    loginInterface = w;
}

void Userinterface::setClient(QTcpSocket *client)
{
    this->client = client;
}

void Userinterface::setDeskPic(QPixmap &pic)
{
    pic = pic.scaled(ui->label_2->size());
    ui->label_2->setPixmap(pic);
}


// 返回登录界面
void Userinterface::on_pushButton_clicked()
{
    this->hide();
    // === 新增：发送下线包 ===
    if (client && client->state() == QTcpSocket::ConnectedState) {
        Pack offlinePack;
        offlinePack.setType(TYPE_USER_OFFLINE);
        // 获取当前登录用户名（需从Widget传递或保存到Userinterface中）
        // 假设Userinterface有currentUsername成员变量，登录时从Widget传入
        offlinePack << currentUsername;
        offlinePack >> client;
    }

    this->client->disconnectFromHost();
    loginInterface->show();
}

void Userinterface::dragEnterEvent(QDragEnterEvent *event)
{
    event->acceptProposedAction();
}

void Userinterface::dropEvent(QDropEvent *event)
{
    QString filepath = event->mimeData()->urls()[0].toLocalFile();
    QString filename = filepath.split("/").last();
    qDebug() << filename;

    Pack p1,p2,p3;
    p1.setType(TYPE_FILE_UPLOAD_REQUEST);
    p2.setType(TYPE_FILE_UPLOADING);
    p3.setType(TYPE_FILE_UPLOAD_END);

    file.setFileName(filepath);
    file.open(QFile::ReadOnly);


    // ① 将文件名发给服务器
    p1 << filename;
    p1 >> client;

    // ② 将文件内容发给服务器
    while(1){
        QByteArray arr = file.read(4096);// 读取文件中4096字节的数据,存入arr里面
        if(arr.isEmpty()){break;}
        // 将 arr 放到协议包中发给服务器
        p2.append(arr.data(),arr.size());// 将arr中的数据，存入协议包p2
        p2 >> client;// p2发送给服务器
    }

    // ③ 发送一个结束通知给服务器，通知服务器文件传输完成

    p3 >> client;
    file.close();
}

// 修改文件上传相关函数，添加错误处理
void Userinterface::on_pushButton_2_clicked()
{
    QString filepath = QFileDialog::getOpenFileName(this,"上传文件","D:/");
    if (filepath.isEmpty()) return; // 用户取消选择

    QString filename = filepath.split("/").last();
    qDebug() << filename;

    Pack p1,p2,p3;
    p1.setType(TYPE_FILE_UPLOAD_REQUEST);
    p2.setType(TYPE_FILE_UPLOADING);
    p3.setType(TYPE_FILE_UPLOAD_END);

    file.setFileName(filepath);
    if (!file.open(QFile::ReadOnly)) {
        QMessageBox::warning(this, "错误", "无法打开文件");
        return;
    }

    p1 << filename;
    p1 >> client;

    // 添加上传状态提示
    showStatusMessage("正在上传文件...", 0);

    bool uploadSuccess = true;
    while(1){
        QByteArray arr = file.read(4096);
        if(arr.isEmpty()) break;

        p2.append(arr.toStdString().data(), arr.size());
        p2 >> client;
        
        // 检查客户端状态
        if (client->state() != QTcpSocket::ConnectedState) {
            uploadSuccess = false;
            break;
        }
    }

    if (uploadSuccess) {
        p3 >> client;
        showStatusMessage("文件上传成功", 3000);
    } else {
        showStatusMessage("文件上传失败", 3000);
    }

    file.close();
}



void Userinterface::recvDesk(QPixmap pic)
{
    pic = pic.scaled(ui->label_2->size());
    ui->label_2->setPixmap(pic);
    /*
        在这里，套用发送摄像头画面的逻辑，将桌面画面发送给服务器
    */
    QByteArray arr;
    QBuffer buf(&arr);
    pic.save(&buf,"jpg",30);

    Pack pack;
    int image_size=arr.size();

    int writed_size=0;
    while(1){
        if(writed_size+4096>=image_size){
            pack.setType(TYPE_SEND_DESKTOP_END);
            pack.append(arr.data()+writed_size,image_size-writed_size);
            pack>>client;
            break;
        }else{
            pack.setType(TYPE_SENDING_DESKTOP);
            pack.append(arr.data()+writed_size,4096);
            
            // 正确示例
            //client->write(data, size);
            pack >> client;
        }
        writed_size+=4096;
    }
}

void Userinterface::onMessageWindowClosed()
{
    msg = nullptr; // 窗口销毁后，指针重置为nullptr
}



void Userinterface::on_pushButton_5_clicked()
{
    thread->start();
}

void Userinterface::on_pushButton_6_clicked()
{
    thread->stopping();
    thread->wait();
    ui->label_2->clear();

    
}

void Userinterface::on_pushButton_7_clicked()
{
    Form1 *form = new Form1(this);  // 以当前窗口为父对象，避免内存泄漏
        // 显示Form窗口
        form->show();
}

// 添加实现
void Userinterface::showStatusMessage(const QString& message, int timeout) {

}

void Userinterface::on_pushButton_3_clicked()
{
    // 1. 模拟/实际获取当前位置（示例用字符串，实际可调用定位 API）
        // 这里写死测试，若有真实定位逻辑（如 QGeoPositionInfoSource）替换即可
        QString currentLocation = "XX市XX区XX街道XX号";

        // 2. 模拟/实际获取要拨打的电话（家人、急救）
        // 若需要用户输入，可用 QInputDialog，这里写死测试
        QString familyPhone = "12345678901";
        QString emergencyPhone = "120";

        // 3. 拼接要发送的内容
        QString sendContent = QString("已拨打急救电话【%1】、家人电话【%2】，当前位置：%3，急救人员正在赶来")
                              .arg(emergencyPhone)
                              .arg(familyPhone)
                              .arg(currentLocation);

        // 4. 弹窗提示用户
        QMessageBox::information(this,
                                 "求助通知",
                                 sendContent,
                                 QMessageBox::Ok);
}

void Userinterface::on_pushButton_message_clicked()
{
    if (!msg) {
        msg = new myMessage(this);
        msg->setWindowFlags(Qt::Window | Qt::WindowCloseButtonHint);
        msg->setSocket(client);
        setMyMessage(msg); // 保存消息窗口指针
    }

    msg->show();
    msg->activateWindow();
}
