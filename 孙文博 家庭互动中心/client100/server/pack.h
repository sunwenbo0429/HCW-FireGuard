#ifndef PACK_H
#define PACK_H

#include <cstring>
#include <vector>
#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>


enum Type{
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
    BACK_ERR,
    BACK_USER_NOT_ONLINE,  // 添加这个枚举值
};

using std::string;
using std::vector;
// 在pack.h中添加视频帧头结构
struct VideoFrameHeader {
    uint32_t frameId;         // 帧标识
    uint32_t totalSize;       // 总帧大小
    uint32_t chunkSize;       // 当前分片大小
    uint32_t chunkOffset;     // 当前分片偏移
    uint8_t compressionType;  // 压缩类型 (0=JPEG, 1=PNG)
    uint8_t quality;          // 压缩质量
    char targetUser[32];      // 目标用户名
    uint16_t reserved;        // 保留字段
};

class Pack
{
	
private:
    int pack_size = 12;// 记录整个协议包大小，方便服务器知道当前发过去的协议包有多大
    Type type;
    Back back;
    char buf[4096] = "";
    int used = 0;
public:
    Pack();
    void append(const string& val);// 将外部的字符串数据，写入协议包的buf里面
	void append(const char* p,int size);
    vector<string> readAll();// 读取协议包的buf所有字符串
	void readAll(char* buf,int size);
    Pack& operator<<(const string& val);
    void operator>>(int client);
    
    void setType(Type type);
    void setBack(Back back);
    void setSize(int size);

    int size(); // pack_size的get接口
    Type getType();
    Back getBack();
};

#endif // PACK_H

