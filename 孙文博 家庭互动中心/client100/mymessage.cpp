#include "mymessage.h"
#include "ui_mymessage.h"
#include <QTextCursor>
#include <QDateTime>
#include "pack.h"
#include "frienditem.h"
#include <QMessageBox>
#include <QScrollBar>
#include "userinterface.h"  // 关键：包含Userinterface头文件
#include <QPixmap>
#include <QBuffer>
#include <QImageReader>
#include <QColorDialog>
#include "audiooutput.h"

myMessage::myMessage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::myMessage),
    msgabs(nullptr),
    socket(nullptr),
    isVoiceCalling(false)  // 初始化语音通话状态为false
{
    ui->setupUi(this);
    // 初始化音频输入输出对象
    audioInput = new AudioInput(this);
    audioOutput = new AudioOutput(this);
    // 关联音频输入的信号（录制的音频数据）到自定义槽函数
    connect(audioInput, &AudioInput::sndVoice, this, &myMessage::onAudioReceived);
    msgabs=new Abs(this);
 QObject::connect(msgabs,&Abs::sndImage,this,&myMessage::recvImage);
 QFile file(":/qrc/mymessage (2).qss");
      if(file.open(QFile::OpenModeFlag::ReadOnly)){
          this->setStyleSheet(file.readAll());
      }
}

myMessage::~myMessage()
{
    delete ui;
    // 停止摄像头
    if (msgabs) {
        msgabs->camera_stop();
        delete msgabs;
    }
    if (audioInput) delete audioInput;
    if (audioOutput) delete audioOutput;
}

void myMessage::showReceivedMessage(const QString &sender, const QString &msg, const QString &time, bool showTime)
{
    // 添加过滤：如果发送者是自己，则不显示
    if (sender == currentUsername) {
        qDebug() << "忽略自己发送的消息，sender=" << sender << "，currentUsername=" << currentUsername;
        return;
    }

    qDebug() << "收到消息：发送者=" << sender << "，当前聊天对象=" << currentChatUser << "，消息内容=" << msg;

    // 如果当前没有选择聊天对象，或者消息是发给当前聊天对象的，则显示
    bool shouldShow = currentChatUser.isEmpty() || currentChatUser == sender;
    qDebug() << "是否显示消息：" << shouldShow;

    if (shouldShow) {
        if (showTime) {
            ui->textBrowser->append(QString("[%1]").arg(time));
        }
        addMessageToChat(QString("%1: %2").arg(sender).arg(msg), QColor(0, 0, 255), Qt::AlignLeft);
    } else {
        qDebug() << "消息不是发给当前聊天对象的，忽略";
    }

    chatHistory[sender].append(QString("[%1] %2: %3").arg(time).arg(sender).arg(msg));
}

// 修复setSocket方法中的语法错误
void myMessage::setSocket(QTcpSocket *s)
{
    socket = s;
}


// 只保留4参数版本
void myMessage::addMessageToChat(const QString &sender, const QString &message, const QString &time, bool isSelf)
{
    QTextCursor cursor = ui->textBrowser->textCursor();
    cursor.movePosition(QTextCursor::End);

    // 设置文本格式
    QTextCharFormat format;
    if (isSelf) {
        format.setForeground(Qt::blue); // 自己发送的消息为蓝色
        cursor.insertText(QString("[%1] 我: ").arg(time), format);
    } else {
        format.setForeground(Qt::red); // 收到的消息为红色
        cursor.insertText(QString("[%1] %2: ").arg(time).arg(sender), format);
    }

    // 插入消息内容
    format.setForeground(Qt::black);
    cursor.insertText(message + "\n", format);

    ui->textBrowser->setTextCursor(cursor);
    ui->textBrowser->verticalScrollBar()->setValue(ui->textBrowser->verticalScrollBar()->maximum());
}


void myMessage::on_onlineList_itemClicked(QListWidgetItem *item)
{
    //忽略无效项（如标题项）
   if (!item) return;

    // 获取选中的用户名（从自定义friendItem中提取）
   friendItem* friendWidget = qobject_cast<friendItem*>(ui->onlineList->itemWidget(item));
   if (!friendWidget) return; // 确保是有效的好友项

   QString selectedUser = friendWidget->getFriendName(); // 需要在friendItem中添加getter方法
 qDebug() << "选中的用户：" << selectedUser;
   if (selectedUser.isEmpty() || selectedUser == currentChatUser) return; // 避免重复切换

    // 更新当前聊天对象
   currentChatUser = selectedUser;
   qDebug() << "当前聊天对象更新为：" << currentChatUser;

    // 更新窗口标题
   setWindowTitle(QString("与 %1 聊天").arg(currentChatUser));

    // 切换聊天内容：清空当前窗口并加载历史记录
  ui->textBrowser->clear();
   if (chatHistory.contains(currentChatUser)) {
       for (const QString &msg : chatHistory[currentChatUser]) {
           ui->textBrowser->append(msg); // 显示历史消息
        }
        // 滚动到底部
        ui->textBrowser->moveCursor(QTextCursor::End);
   }
}

void myMessage::addMessageToChat(const QString &text, const QColor &color, Qt::Alignment alignment)
{
    // 保存当前光标位置
    QTextCursor cursor = ui->textBrowser->textCursor();
    cursor.movePosition(QTextCursor::End);

    // 设置对齐方式
    QTextBlockFormat blockFormat = cursor.blockFormat();
    blockFormat.setAlignment(alignment);
    cursor.setBlockFormat(blockFormat);

    // 设置文本颜色
    QTextCharFormat charFormat = cursor.charFormat();
    charFormat.setForeground(color);
    cursor.setCharFormat(charFormat);

    // 插入文本
    cursor.insertText(text);
    cursor.insertBlock(); // 换行

    // 更新光标并滚动到底部
    ui->textBrowser->setTextCursor(cursor);
    ui->textBrowser->ensureCursorVisible(); // 确保光标可见
    qDebug() << "添加消息到聊天窗口：" << text;
}

// 实现closeEvent函数
void myMessage::closeEvent(QCloseEvent *event)
{
    // 这里添加关闭窗口时的处理逻辑
    event->accept(); // 接受关闭事件
  if(parentWidget()) {
        parentWidget()->show();
   }
}

void myMessage::on_pushButton_send_clicked()
{
    QString msgContent = ui->textEdit->toPlainText();
    if (msgContent.isEmpty()) {
        QMessageBox::warning(this, "提示", "消息不能为空");
        return;
    }

    // 获取当前时间
    QDateTime currentTime = QDateTime::currentDateTime();
    QString timeStr = currentTime.toString("yyyy-MM-dd hh:mm:ss");

    // 打包消息
    Pack pack;
    pack.setType(TYPE_MESSAGE);
    // 发送4个字段：sender、targetUser、message、time
    pack << currentUsername << currentChatUser << msgContent << timeStr;
    // 发送消息
    pack >> socket;

    // 在自己的聊天窗口显示发送的消息
    addMessageToChat(currentUsername, msgContent, timeStr, true);

    // 清空输入框
    ui->textEdit->clear();
}

void myMessage::on_pushButton_exit_clicked()
{
    this->hide();
}

void myMessage::updateOnlineListUI(const QStringList &users)
{
    ui->onlineList->clear(); // 清空现有列表
    // 计算在线人数（users列表的大小）
    int onlineCount = users.size();
    // 更新显示在线人数的标签
    for (const QString& username : users) {
        // 创建自定义列表项（使用friendItem）
        friendItem* itemWidget = new friendItem(ui->onlineList); // 指定父控件
        itemWidget->setFriendName(username);
        itemWidget->setFriendStatus(true);
        itemWidget->setHeadImage(":/default_avatar.png");

        // 确保自定义控件有合适的大小
        itemWidget->setMinimumSize(200, 60); // 设置最小尺寸确保可见

        QListWidgetItem* item = new QListWidgetItem(ui->onlineList);
        item->setSizeHint(itemWidget->sizeHint()); // 设置合适的大小提示
        ui->onlineList->setItemWidget(item, itemWidget);
    }

    // 强制刷新布局
    ui->onlineList->updateGeometry();
    ui->onlineList->update();
}

void myMessage::handleOnlineList(const Pack& pack) {
    // 从数据包中读取在线用户列表（服务器写入的是QStringList）
    QStringList onlineUsers = pack.readAll(); // 假设Pack有readAll()返回QStringList
    updateOnlineListUI(onlineUsers);
}

void myMessage::recvVoice(const QByteArray &voice)
{
    output->outPutVoice(voice);
}

void myMessage::setCurrentUsername(const QString &username)
{
    currentUsername = username;
}


//聊天界面视频
void myMessage::on_pushButton_4_clicked()
{
    // 获取当前选中的好友项
    /*QListWidgetItem *currentItem = ui->onlineList->currentItem();
    if (!currentItem) {
        QMessageBox::warning(this, "提示", "请先选择要视频聊天的好友");
        return;
    }

    // 获取选中的好友名称
    friendItem* friendWidget = qobject_cast<friendItem*>(ui->onlineList->itemWidget(currentItem));
    if (!friendWidget) {
        QMessageBox::warning(this, "提示", "无效的好友项");
        return;
    }

    targetUser = friendWidget->getFriendName();
    if (targetUser.isEmpty()) {
        QMessageBox::warning(this, "提示", "无法获取好友名称");
        return;
    }

    // 设置目标用户到Abs实例中
    msgabs->setTargetUser(targetUser);*/
 msgabs->camera_start();
    // 发送视频目标用户信息给服务器
    /*Pack pack;
    pack.setType(TYPE_VIDEO_TARGET);
    pack << targetUser;  // 修复：使用正确的方式添加目标用户
    pack >> socket;*/

    // 显示当前窗口
    this->show();
    this->resize(800, 600);
}

// 添加一个停止视频的槽函数
void myMessage::on_pushButton_stop_video_clicked()
{
    if (msgabs) {
        msgabs->camera_stop();
        ui->label_video->clear();
        ui->label_rev_video->clear();
    }
}

void myMessage::recvImage(QImage &image)
{
    // 现在，参数image就是摄像头拍摄到的画面
    QImage lb_image = image.scaled(ui->label_video->size());// 将摄像头拍摄到的画面，大小适应成label的大小

    QPixmap pic = QPixmap::fromImage(lb_image);// 将lb_image 转换成 QPixmap 类型，因为label里面，只能显示QPximap类型的图片
    ui->label_video->setPixmap(pic);// 将 pic 设置到 label上去


// 画面就在这发送了，画面发送的逻辑：将图片转换成字节流，写入协议包，通过协议包进行发送
// 结论就是：将QImage 转换成 QByteArray
    QByteArray arr;// 创建一个字节流对象
    QBuffer buf(&arr); // 以 arr指向的地址为缓存区，创建buf，如果向buf中写入内容，相当于向arr中写入内容
    lb_image.save(&buf,"jpg",30/*最后一个参数为图片的转换质量，根据实际情况自己调节*/); // 将 图片 lb_image 保存到buf里面去。
    // 到此为止，图片的所有内容就转换成字节流保存到 arr里面了

    Pack pack;
    int image_size = arr.size(); // 图片总大小
    //qDebug() << image_size;
    int writed_size = 0;// 记录一帧已发送多少字节，方便计算什么时候发送了最后一包图片

    while(1){
        if(writed_size + 4096 >= image_size){
            // 如果在当前已发送图片字节数的基础上，再发送4096字节，超出图片总大小，说明本次发送是一帧图片的最后一包

            // 将图片 arr 存入协议包
            pack.setType(TYPE_SEND_CAMERA_END);
            pack.append(arr.data()+writed_size,image_size - writed_size);
            pack >> socket;
            break;
        }else{
            // 一帧图片的前面几包
            pack.setType(TYPE_SENDING_CAMERA);
            pack.append(arr.data()+writed_size,4096);
            pack >> socket;
        }
        writed_size += 4096;
    }
}

void myMessage::setPic(QPixmap &pic)
{
        pic = pic.scaled(ui->label_rev_video->size());
        ui->label_rev_video->setPixmap(pic);
}

void myMessage::sendVoiceData(const QByteArray &data)
{
    if (!isVoiceCalling || targetUser.isEmpty() || !socket) return;

    // 打包语音数据
    Pack pack;
    pack.setType(TYPE_VOICE);  // 需要在Type枚举中添加此类型
    pack << currentUsername << targetUser;
    pack.append(data.data(), data.size());  // 添加音频二进制数据
    pack >> socket;
}
// 新增：音频数据接收槽函数（将录制的音频数据直接播放，模拟"识别"后播放）
void myMessage::onAudioReceived(const QByteArray &data)
{
    // 这里可以添加音频识别逻辑（如调用语音识别API）
    // 简化处理：直接将录制的音频数据通过AudioOutput播放
    audioOutput->outPutVoice(data);
}


void myMessage::on_pushButton_5_clicked()
{
    if (!isAudioActive) {
        // 开始音频录制
        audioInput->start();

        isAudioActive = true;
        // 可选：修改按钮文本提示状态
        QMessageBox::information(this, "提示", "语音通话已开始");

    } else {
        // 停止音频录制（QAudioInput没有直接stop，通过关闭设备实现）
        if (audioInput->input) {
            audioInput->input->stop();
        }
        ui->textEdit->append("");
        isAudioActive = false;
        // 可选：恢复按钮文本

    }
}

void myMessage::on_pushButton_voice_end_clicked()
{
    // 停止音频录制（QAudioInput没有直接stop，通过关闭设备实现）
    if (audioInput->input) {
        audioInput->input->stop();
    }
    ui->textEdit->append("");
    isAudioActive = false;
    // 可选：恢复按钮文本

    QMessageBox::information(this, "提示", "语音通话已结束");
}

void myMessage::on_pushButton_clicked()
{
    // 弹出颜色选择对话框，初始颜色设为黑色
    QColor color = QColorDialog::getColor(Qt::black, this, tr("选择文本颜色"));

    // 检查用户是否选择了有效颜色（未点击取消按钮）
    if (color.isValid())
    {
        // 应用颜色到textEdit
        QPalette textEditPalette = ui->textEdit->palette();
        textEditPalette.setColor(QPalette::Text, color);
        ui->textEdit->setPalette(textEditPalette);

        // 应用颜色到textBrowser
        QPalette textBrowserPalette = ui->textBrowser->palette();
        textBrowserPalette.setColor(QPalette::Text, color);
        ui->textBrowser->setPalette(textBrowserPalette);
    }
}


void myMessage::on_pushButton_2_clicked()
{
    // 创建表情选择对话框
    QDialog emojiDialog(this);
    emojiDialog.setWindowTitle(tr("选择表情"));
    emojiDialog.setMinimumSize(400, 300);

    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(&emojiDialog);

    // 创建网格布局用于展示表情，设置间距
    QGridLayout *emojiLayout = new QGridLayout();
    emojiLayout->setSpacing(10); // 设置表情之间的间距
    emojiLayout->setContentsMargins(15, 15, 15, 15); // 设置布局边距

    // 定义常用表情（使用Unicode表情符号）
    QStringList emojis = {
        "😀", "😁", "😂", "🤣", "😃", "😄", "😅", "😆",
        "😉", "😊", "🙂", "🙃", "😋", "😎", "😍", "😘",
        "🥰", "😗", "😙", "👍", "👎", "👊", "✊", "👏",
        "🎉", "🎊", "❤️", "💔", "🔥", "🥳", "🤩", "😢"
    };

    // 将表情添加到布局中
    int row = 0;
    int col = 0;
    for (const QString &emoji : emojis) {
        QPushButton *btn = new QPushButton(emoji);
        btn->setFont(QFont("Segoe UI Emoji", 18)); // 稍大一点的字体
        btn->setFixedSize(50, 50); // 增大按钮尺寸
        btn->setStyleSheet("QPushButton { border-radius: 5px; }"
                          "QPushButton:hover { background-color: #E0F0FF; }"
                          "QPushButton:pressed { background-color: #C0E0FF; }");
        emojiLayout->addWidget(btn, row, col);

        // 连接按钮点击信号，点击时插入表情（不关闭对话框）
        connect(btn, &QPushButton::clicked, [=]() {
            // 获取textEdit的光标
            QTextCursor cursor = ui->textEdit->textCursor();
            // 插入表情，后面加一个空格使表情之间有间隔
            cursor.insertText(emoji + " ");
            // 更新光标位置
            ui->textEdit->setTextCursor(cursor);
            // 保持对话框打开，支持连续选择
        });

        col++;
        if (col >= 8) { // 每行显示8个表情
            col = 0;
            row++;
        }
    }

    // 添加一个分隔线
    QFrame *line = new QFrame();
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);

    // 添加完成按钮
    QPushButton *doneBtn = new QPushButton(tr("完成"));
    doneBtn->setStyleSheet("QPushButton { padding: 6px 15px; }");
    connect(doneBtn, &QPushButton::clicked, &emojiDialog, &QDialog::accept);

    // 底部按钮布局
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();
    btnLayout->addWidget(doneBtn);
    btnLayout->addStretch();

    // 组装主布局
    mainLayout->addLayout(emojiLayout);
    mainLayout->addWidget(line);
    mainLayout->addLayout(btnLayout);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    // 显示表情对话框
    emojiDialog.exec();
}


