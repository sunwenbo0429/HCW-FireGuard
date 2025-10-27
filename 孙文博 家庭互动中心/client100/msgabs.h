#ifndef MSGABS_H
#define MSGABS_H

#include <QWidget>
#include <QString>

namespace Ui {
class MsgAbs;
}

class MsgAbs : public QWidget
{
    Q_OBJECT

public:
    explicit MsgAbs(QWidget *parent = 0);
    ~MsgAbs();
    void setTargetUser(const QString &user); // 设置目标用户
    // 在 MsgAbs 类实现中添加 getter 方法
    QString getTargetUser() const
    {
        return targetUser; // 返回私有成员值
    }
public slots:
    void on_pushButton_start_clicked();
    void on_pushButton_stop_clicked();
    void displayVideoFrame(const QImage &image); // 添加显示视频画面的槽函数

signals:
    void videoStopped(); // 添加视频停止信号

private:
    Ui::MsgAbs *ui;
    QString targetUser; // 视频对象用户
    bool isVideoRunning; // 视频是否正在运行
};

#endif // MSGABS_H
