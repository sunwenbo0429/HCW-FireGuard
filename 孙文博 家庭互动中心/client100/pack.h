#ifndef PACK_H
#define PACK_H

#include <QTcpSocket>
#include <QObject>
#include <vector>
#include <string>
#include <QString>
#include <QStringList>

enum Type {
    TYPE_REGIST,
    TYPE_LOGIN,
    TYPE_FILE_UPLOAD_REQUEST,
    TYPE_FILE_UPLOADING,
    TYPE_FILE_UPLOAD_END,
    TYPE_SENDING_CAMERA,
    TYPE_SEND_CAMERA_END,
    TYPE_RECV_CAMERA,          // 接收端：摄像头分片（新增）
    TYPE_RECV_CAMERA_END,      // 接收端：摄像头结束（新增）
    TYPE_VIDEO_TARGET, // 新增：视频目标用户信息
    TYPE_SENDING_DESKTOP,
    TYPE_SEND_DESKTOP_END,
    TYPE_RECV_DESKTOP,         // 接收端：桌面分片（新增）
    TYPE_RECV_DESKTOP_END,      // 接收端：桌面结束（新增）
    TYPE_SCHEDULE_SAVE,
    TYPE_SCHEDULE_UPDATE,
    TYPE_SCHEDULE_DELETE,
    TYPE_SCHEDULE_QUERY,
    TYPE_SCHEDULE_QUERY_ALL,
    TYPE_USER_ONLINE,
    TYPE_USER_OFFLINE,
    TYPE_ONLINE_LIST,
    TYPE_MESSAGE,
    TYPE_MESSAGE_ACK,
        TYPE_VIDEO_FRAME,        // 统一视频帧类型
    TYPE_VIDEO_FRAME_END,    // 视频帧结束
    TYPE_VOICE_START,    // 语音通话开始
    TYPE_VOICE_END,      // 语音通话结束
    TYPE_VOICE,          // 语音数据
    TYPE_VOICE_ACK       // 语音相关确认
};

// 协议包发给服务器之后，服务器要处理，如果处理成功，服务器发给客户端的协议包里面的Back，就是SUCCESS
enum Back{
    BACK_SUCCESS,
    BACK_ERR
};

class Pack
{
private:
    int pack_size = 12;// 记录整个协议包大小，方便服务器知道当前发过去的协议包有多大
    Type type;
    Back back;
    char buf[4096] = "";
    int used = 0;
    QString list;
public:
    Pack();
    void setType(Type type);
    void setBack(Back back);
    void setSize(int size);
    int size();
    Type getType()const;
    Back getBack()const;
    void append(const QString &val);
    void append(const char *p, int size);
    QStringList readAll()const;
    QByteArray readAll(int size);
    // 新增：读取数据到指定缓冲区
       void readAll(char* buf, int size) const; // 添加此行
    QByteArray packData() const;
    void clear(); // 添加方法声明
    Pack &operator<<(const QString &val);
    void operator>>(QTcpSocket *client);
};

#endif // PACK_H
