#ifndef MYMESSAGE_H
#define MYMESSAGE_H

#include <QWidget>
#include <QCloseEvent>
#include <QListWidgetItem>
#include <QColor>
#include <QMap>
#include <QTcpSocket>
#include "pack.h"
#include "frienditem.h"
#include <QListWidget>
#include "abs.h"
#include <QTextCursor>
#include <QLabel>
#include <QStringList>
#include "audioinput.h"
#include "audiooutput.h"
#include "ui_mymessage.h"  // 关键：包含UI自动生成的头文件


class Userinterface;  // 关键：声明Userinterface类存在
namespace Ui {
class myMessage;
}

class myMessage : public QWidget
{
    Q_OBJECT

signals:
    void videoFrameReceived(const QImage& image);

private slots:
    void on_onlineList_itemClicked(QListWidgetItem *item);
    void on_pushButton_send_clicked();
    void on_pushButton_exit_clicked();
    void on_pushButton_4_clicked();
    void on_pushButton_stop_video_clicked();




    void on_pushButton_5_clicked();

    // 添加语音数据发送槽函数
    void sendVoiceData(const QByteArray& data);




    void on_pushButton_voice_end_clicked();

    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

public:
    explicit myMessage(QWidget *parent = nullptr);
    ~myMessage();
    void setSocket(QTcpSocket *s);
    void setCurrentUsername(const QString &username);
    void showReceivedMessage(const QString &sender, const QString &message, const QString &time, bool showTime = true);
    void handleOnlineList(const QStringList &onlineUsers);
    void handleOnlineList(const Pack& pack);
    void recvVoice(const QByteArray& voice);
    QLabel* getLabelVideo() { return ui->label_rev_video; }
    void sendVideoFrame(const QImage& image);
    void recvImage(QImage &image);
    void setPic(QPixmap &pic);
private:
    Ui::myMessage *ui;
    QTcpSocket *socket;
    QString currentUsername;
    QString currentChatUser;
    Abs* msgabs;
    QString targetUser;
    AudioInput* input;
    AudioOutput* output;
    QMap<QString, QStringList> chatHistory;

    // 在private中添加
    bool isVoiceCalling;                  // 语音通话状态标记


    void updateOnlineListUI(const QStringList& users);
    void addMessageToChat(const QString &sender, const QString &message, const QString &time, bool isSelf);
    void addMessageToChat(const QString &text, const QColor &color, Qt::Alignment alignment);
    void closeEvent(QCloseEvent *event) override;
    AudioInput *audioInput;    // 音频输入（录制）
    AudioOutput *audioOutput;  // 音频输出（播放）
    bool isAudioActive;        // 标记音频是否正在运行
    void onAudioReceived(const QByteArray &data);
};

#endif // MYMESSAGE_H
