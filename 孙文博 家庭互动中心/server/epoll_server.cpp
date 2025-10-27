#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>
#include <semaphore.h>
#include <wait.h>
#include <signal.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <semaphore.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <sys/un.h>
#include <sys/epoll.h>
#include <iostream>
#include <map>
#include <list>
#include <vector>
#include <dirent.h>

#include "pack.h"
#include "dbhelper.h"


using namespace std;


void sendOnlineListToClient(int target_client);

bool client_handler(int client,dbHelper& db);


struct User{
	string username;
	FILE* fp;
	string videoTarget; // 视频目标用户
	// 处理分包时需要以下3个数据
	Pack readed_pack; // 用来暂存已经读取到的部分协议包 以及 用来拼接未读取的协议包
	int readed_pack_size = 0; // 用来记录已读协议包的大小
	int unreaded_pack_size = 0; // 用来记录未读协议包的大小

	 // 处理4个字节的size 发生分包的可能性
	int readed_size = 0;
	int readed_size_size = 0;
	int unreaded_size_size = 0;
};

template <class T1,class T2>
class mymap:public map<T1,T2>{
public:
    // 重命名查找函数，避免与operator[]冲突
    int findByUsername(const string& name){
        for(const auto& ele:*this){
            if(ele.second.username == name){
                return ele.first;
            }
        }
        return -1;
    }

    T2& operator[](const T1& key){
        return this->map<T1,T2>::operator[](key);
    }
};
pthread_mutex_t map_mutex = PTHREAD_MUTEX_INITIALIZER;
mymap<int,User> m;// 键为：客户端套接字，值为 User 对象
// 这个map的作用为：存储所有在线用户的套接字信息和用户的相关信息



int main(int argc, const char *argv[])
{
	if(argc < 2){
		printf("请末端口号\n");
		return 1;
	}

	dbHelper db("user.db");

	short port = atoi(argv[1]);
	// "abc123" -> 0
	int server = socket(AF_INET,SOCK_STREAM,0);

	struct sockaddr_in addr = {0};
	addr.sin_family = AF_INET;	
	addr.sin_port = htons(port);
	addr.sin_addr.s_addr = inet_addr("0.0.0.0");

	if(bind(server,(struct sockaddr*)&addr,sizeof(addr)) == -1){
		perror("bind");
		return 1;
	}

	listen(server,10);

	// 创建epoll监视列表
	int epfd = epoll_create1(EPOLL_CLOEXEC);

	// 将 0 和 server 添加进入监视列表
	//struct epoll_event epoll_stdin = {.events = EPOLLIN ,data:{fd:server}};
	struct epoll_event epoll_stdin = {events : EPOLLIN , data:{fd:0}};
	struct epoll_event epoll_server = {events : EPOLLIN , data:{fd : server}};

	epoll_ctl(epfd,EPOLL_CTL_ADD,0,&epoll_stdin);
	epoll_ctl(epfd,EPOLL_CTL_ADD,server,&epoll_server);
	int eplen = 2;


	while(1){
		// 提前准备一个激活列表
		struct epoll_event list[20] = {0};
		int count = epoll_wait(epfd,list,eplen,-1);

		for(int i=0;i<count;i++){
			// list里面全都是激活的描述符，最多判断一下 ，以何种方式激活的

			// 将激活的具体描述符单独取出
			int fd = list[i].data.fd;
			if(fd == 0){
				char buf[1024] = "";
				scanf("%s",buf);
				getchar();
				printf("键盘输入数据:%s\n",buf);
				continue;
			}

			if(fd == server){
				printf("有客户端连接\n");
				struct sockaddr_in client_addr = {0};
				socklen_t client_len = sizeof(client_addr);
				int client = accept(server,(struct sockaddr*)&client_addr,&client_len);
				printf("新连接的客户端的ip = %s\n",inet_ntoa(client_addr.sin_addr));
				printf("新连接的客户端的port = %d\n",ntohs(client_addr.sin_port));

				struct epoll_event epoll_client = {events : EPOLLIN , data:{fd : client}};
				epoll_ctl(epfd,EPOLL_CTL_ADD,client,&epoll_client);
				eplen ++;
	

				continue;
			}

			// 剩下的都是客户端描述符
			bool res = client_handler(fd,db);// 这个函数用来写处理客户端的逻辑
			if(res == false){
				epoll_ctl(epfd,EPOLL_CTL_DEL,fd,nullptr);
				m.erase(fd);
			}
		}
		
	}
	return 0;
}

bool client_handler(int client,dbHelper& db){
	while(1){
		int size = 0;
		int res = 0;
		Pack pack;
	
		if(m[client].unreaded_pack_size != 0){
			res=recv(client,(char*)&m[client].readed_pack + m[client].readed_pack_size,m[client].unreaded_pack_size,MSG_DONTWAIT);
			if(res != m[client].unreaded_pack_size){
				// 这里只要更新下已读大小和未读大小，保证下一次进入当前分支的时候，能够根据已读大小和未读大小，读取对应的数据以及存放到对应的地方
				m[client].readed_pack_size += res;
				m[client].unreaded_pack_size -= res;
				break;
			}

			pack = m[client].readed_pack;
			// 处理完分包记得 unreaded_pack_size = 0;
			m[client].unreaded_pack_size = 0;
		}else{

			if(m[client].unreaded_size_size != 0){
				recv(client,(char*)&m[client].readed_size + m[client].readed_size_size,m[client].unreaded_size_size,MSG_DONTWAIT);
				size = m[client].readed_size;
				m[client].unreaded_size_size = 0;
			}else{

				// else 部分为正常读取数据：先读4字节，再读剩余字节数，可能处理分包
				res = recv(client,(char*)&size,4,MSG_DONTWAIT);
				if(res == -1){
					//cout << "退出循环" << endl;
					return true;
				}else if(res == 0){
					cout << "4字节recv结束" << endl;
					return false;
				}

				if(res != 4){
					memcpy(&m[client].readed_size,&size,m[client].readed_size_size);
					m[client].readed_size_size = res;
					m[client].unreaded_size_size = 4 - res;
					break;
				}
			}


			res = recv(client,(char*)&pack+4,size-4,MSG_DONTWAIT);
			if(res == 0){
				cout << "size-4字节recv结束" << endl;
				return false;
			}else if(res == -1){
				return true;
			}
			pack.setSize(size);


			if(res != size-4){
				// 如果实际读取到的字节数 != 想要读取的字节数
				// 说明发生了分包
				cout << "发生分包" << endl;
				memcpy(&m[client].readed_pack,&pack,res+4);// 将已经读取的协议包缓存在每个客户端专属的缓存区 readed_pack 里面
				m[client].readed_pack_size = res + 4;
				m[client].unreaded_pack_size = size - m[client].readed_pack_size;
				break;
			}
		}



		switch(pack.getType()){
			case TYPE_REGIST:{
				vector<string> list = pack.readAll();
				string name = list[0];
				string pswd = list[1];
				bool res = db.regist(name,pswd);
				if(res == true){
					pack.setBack(BACK_SUCCESS);
				}else{
					pack.setBack(BACK_ERR);
				}
				pack >> client; // 将协议包回给客户端
				break;
			}
			case TYPE_LOGIN:{
				vector<string> list = pack.readAll();
				string name = list[0];
				string pswd = list[1];
				bool res = db.login(name,pswd);
				// 在TYPE_LOGIN的case中，登录成功后添加
				if(res == true) {
					pack.setBack(BACK_SUCCESS);
					m[client].username = name;
					
					// 发送用户上线通知 - 改为直接调用sendOnlineListToClient
					sendOnlineListToClient(client);
				}else{
					pack.setBack(BACK_ERR);
				}
				pack >> client; // 将协议包回给客户端
				break;
			}
			// 添加处理TYPE_MESSAGE的case分支
			case TYPE_MESSAGE:{
				vector<string> list = pack.readAll();
				if (list.size() >= 4) {
					string sender = list[0];
					string targetUser = list[1];
					string message = list[2];
					string time = list[3];

					// 打印接收到的消息
					cout << "收到消息：" << sender << " -> " << targetUser << ": " << message << " (" << time << ")" << endl;

					// 创建新的消息包转发
					Pack forwardPack;
					forwardPack.setType(TYPE_MESSAGE);
					forwardPack << sender << targetUser << message << time;

					// 转发给目标用户
					if (targetUser == "all") {
						// 广播消息给所有在线用户
						for (auto& ele : m) {
							if (ele.first != client) {
								forwardPack >> ele.first;
							}
						}
					} else {
						// 查找目标用户的socket - 使用findByUsername方法
						int targetClient = m.findByUsername(targetUser);
						if (targetClient != -1) {
							forwardPack >> targetClient;
						} else {
							// 目标用户不在线，发送错误消息给发送者
							Pack errorPack;
							errorPack.setType(TYPE_MESSAGE_ACK);
							errorPack.setBack(BACK_USER_NOT_ONLINE);
							errorPack << "目标用户不在线";
							errorPack >> client;
						}
					}
				} else {
					cout << "无效的消息包结构，列表大小：" << list.size() << endl;
				}
				break;
			}
			case TYPE_FILE_UPLOAD_REQUEST:{
				cout << "文件上传请求" << endl;
				vector<string> list = pack.readAll();
				if (list.empty()) {
					cout << "文件上传请求包格式错误，列表为空" << endl;
					pack.setBack(BACK_ERR);
					pack >> client; // 通知客户端上传失败
					break;
				}
				string filename = list[0];
				m[client].fp = fopen(filename.data(),"w");
				if(m[client].fp == nullptr){ // 检查文件打开是否成功
					perror("fopen failed");
					pack.setBack(BACK_ERR);
					pack >> client; // 通知客户端上传失败
				}
				break;
			}
			case TYPE_FILE_UPLOADING:{
				cout << "文件上传中" << endl;
				char buf[4096] = "";
				pack.readAll(buf,pack.size()-12);
				// 到此为止，客户端发来的一部分的文件内容，保存到了buf里面
				fwrite(buf,1,pack.size()-12,m[client].fp);
				break;
			}
			case TYPE_FILE_UPLOAD_END:{
				cout << "文件上传完成" << endl;
				fclose(m[client].fp);
				break;
			}
			case TYPE_VIDEO_TARGET:{
    // 读取客户端发送的目标用户名
    char targetBuf[4096] = {0};
    pack.readAll(targetBuf, pack.size() - 12); // 12 = 4字节size + 4字节type + 4字节back
    string targetUser(targetBuf);

    // 记录到当前客户端的User对象中
    m[client].videoTarget = targetUser;
    cout << "客户端 " << m[client].username << " 设置视频目标用户：" << targetUser << endl;
    break;
}
// 在 TYPE_SENDING_CAMERA 和 TYPE_SEND_CAMERA_END 的 case 分支中
case TYPE_SENDING_CAMERA:
case TYPE_SEND_CAMERA_END: {
    // 安全检查
    if (m.find(client) == m.end()) {
        break;
    }

    // 读取视频帧头（仅用于日志打印，不影响转发逻辑）
    char headerBuf[sizeof(VideoFrameHeader)];
    pack.readAll(headerBuf, sizeof(VideoFrameHeader));
    VideoFrameHeader* header = (VideoFrameHeader*)headerBuf;

    // 服务器将接收到的所有视频内容转发给其他所有客户端（与yuan.cpp逻辑一致）
    cout << "转发视频帧: " << m[client].username 
         << ", 帧ID: " << header->frameId << " 给所有在线用户" << endl;
    
    for(auto& ele : m) {
        if (ele.first != client) {  // 排除发送者自己
            pack >> ele.first;
        }
    }
    break;
}


case TYPE_VOICE_START:
case TYPE_VOICE_END:
case TYPE_VOICE: {
    vector<string> list = pack.readAll();
    if (list.size() < 2) {
        cout << "语音包格式错误" << endl;
        break;
    }
    
    string sender = list[0];
    string targetUser = list[1];
    
    // 查找目标客户端
    int targetClient = m.findByUsername(targetUser);
    if (targetClient != -1) {
        pack >> targetClient;  // 转发给目标用户
    } else {
        // 目标用户不在线，通知发送者
        Pack errorPack;
        errorPack.setType(TYPE_VOICE_ACK);
        errorPack.setBack(BACK_USER_NOT_ONLINE);
        errorPack << "目标用户不在线";
        errorPack >> client;
    }
    break;
}


case TYPE_VIDEO_FRAME:
case TYPE_VIDEO_FRAME_END: {
    // 安全检查
    if (m.find(client) == m.end()) {
        break;
    }

    // 读取视频帧头
    char headerBuf[sizeof(VideoFrameHeader)];
    pack.readAll(headerBuf, sizeof(VideoFrameHeader));
    
    VideoFrameHeader* header = (VideoFrameHeader*)headerBuf;
    string targetUser = header->targetUser;

    // 查找目标客户端
    int targetClient = -1;
    for (const auto& pair : m) {
        if (pair.second.username == targetUser) {
            targetClient = pair.first;
            break;
        }
    }

    if (targetClient == -1) {
        cout << "目标用户 " << targetUser << " 不在线" << endl;
        break;
    }

    // 直接转发原始包（不需要修改内容）
    pack >> targetClient;
    
    cout << "转发视频帧: " << m[client].username << " -> " << targetUser 
         << ", 帧ID: " << header->frameId << endl;
    break;
}




// 处理桌面画面转发（改为广播模式）
case TYPE_SENDING_DESKTOP:
case TYPE_SEND_DESKTOP_END: {
    // 创建转发包
    Pack forwardPack = pack;
    forwardPack.setType(
        pack.getType() == TYPE_SENDING_DESKTOP ? TYPE_SENDING_DESKTOP : TYPE_SEND_DESKTOP_END
    );

    // 广播给所有在线用户（除了发送者自己）
    int forwardCount = 0;
    int failCount = 0;
    for (auto& ele : m) {
        int targetClient = ele.first;
        if (targetClient != client) {
            ssize_t sent = write(targetClient, (char*)&forwardPack, forwardPack.size());
            if (sent == forwardPack.size()) {
                forwardCount++;
            } else {
                failCount++;
                cerr << "转发桌面数据到客户端 " << targetClient << " 失败" << endl;
            }
        }
    }
    cout << "桌面转发 - 客户端: " << m[client].username 
         << ", 类型: " << (pack.getType() == TYPE_SENDING_DESKTOP ? "数据帧" : "结束帧")
         << ", 大小: " << pack.size() << " 字节" << endl;
    cout << "已成功转发给 " << forwardCount << " 个客户端" << endl;
    if (failCount > 0) {
        cout << "转发失败 " << failCount << " 个客户端" << endl;
    }
    break;
}
			case TYPE_SCHEDULE_UPDATE: {
				vector<string> list = pack.readAll();
				if (list.size() < 3) {
					pack.setBack(BACK_ERR);
					break;
				}
				
				string oldDate = list[0];
				string newDate = list[1];
				string newEvent = list[2];
				bool res = db.updateSchedule(m[client].username, oldDate, newDate, newEvent);
				
				pack.setBack(res ? BACK_SUCCESS : BACK_ERR);
				pack >> client;
				break;
			}

			case TYPE_SCHEDULE_DELETE: {
				vector<string> list = pack.readAll();
				if (list.empty()) {
					pack.setBack(BACK_ERR);
					break;
				}
				
				string date = list[0];
				bool res = db.deleteSchedule(m[client].username, date);
				
				pack.setBack(res ? BACK_SUCCESS : BACK_ERR);
				pack >> client;
				break;
			}
// 在 epoll_server.cpp 的 client_handler 函数的 switch 语句中添加以下分支
case TYPE_SCHEDULE_SAVE: {
    vector<string> list = pack.readAll();
    // 协议包格式：[用户名, 日期, 日程内容]
    if (list.size() >= 3) {
        string username = list[0];  // 虽然查询时不限制，但保存时仍记录用户名（可选）
        string date = list[1];
        string event = list[2];
        
        // 调用 dbHelper 保存日程
        bool saveResult = db.saveSchedule(username, date, event);
        if (saveResult) {
            pack.setBack(BACK_SUCCESS);
            cout << "用户 " << username << " 的日程保存成功: " << date << " - " << event << endl;
        } else {
            pack.setBack(BACK_ERR);
            cerr << "用户 " << username << " 的日程保存失败" << endl;
        }
    } else {
        // 协议包格式错误
        pack.setBack(BACK_ERR);
        cerr << "TYPE_SCHEDULE_SAVE 协议包格式错误，参数不足" << endl;
    }
    // 向客户端返回处理结果
    pack >> client;
    break;
}
			// 在epoll_server.cpp的switch分支中完善TYPE_SCHEDULE_QUERY和TYPE_SCHEDULE_QUERY_ALL的处理
case TYPE_SCHEDULE_QUERY:
case TYPE_SCHEDULE_QUERY_ALL: {
    vector<string> list = pack.readAll();
    string queryDate = (pack.getType() == TYPE_SCHEDULE_QUERY) ? list[0] : ""; // 区分查询类型
    
    // 从数据库查询日程（调用dbhelper的querySchedules方法）
    auto schedules = db.querySchedules(m[client].username, queryDate);
    
    // 构建响应包
    Pack responsePack;
    responsePack.setType(pack.getType()); // 保持类型一致（便于客户端识别）
    responsePack.setBack(BACK_SUCCESS);
    
    // 将查询结果（date和event成对）写入包中
    for (const auto& item : schedules) {
        responsePack << item.first;  // date
        responsePack << item.second; // event
    }
    
    // 发送响应包给客户端
    responsePack >> client;
    break;
}
			// 在epoll_server.cpp中添加消息处理case
			case TYPE_USER_ONLINE: {
			    // 用户上线后通知所有在线用户
			    cout<<"用户上线"<<endl;
			    
			    // 为每个客户端发送在线列表
			    for(auto& ele : m) {
			        sendOnlineListToClient(ele.first);
			    }
			    break;
			}
			// 修改 TYPE_USER_OFFLINE 分支
			case TYPE_USER_OFFLINE: {
			    // 处理用户下线逻辑（通常在客户端断开连接时触发）
			    cout<<"用户下线"<<endl;
			    string offlineUser = m[client].username;
			    m.erase(client); // 从在线列表移除
			    
			    // 通知所有在线用户更新列表
			    for(auto& ele : m) {
			        Pack notifyPack;
			        notifyPack.setType(TYPE_ONLINE_LIST);
			        
			        // 打包所有在线用户名，但排除当前客户端自己
			        for(auto& user : m) {
			            if (!user.second.username.empty() && user.first != ele.first) {
			                notifyPack << user.second.username;
			            }
			        }
			        
			        notifyPack >> ele.first;
			    }
			    break;
			}
			default:
				break;
		}

		//return true;
	}
		return true;
}

// 在epoll_server.cpp中添加该函数，可放在client_handler函数上方
// 修改 sendOnlineListToClient 函数
void sendOnlineListToClient(int target_client) {
    // 创建协议包并设置类型为在线列表同步
    Pack pack;
    pack.setType(TYPE_ONLINE_LIST);
    pack.setBack(BACK_SUCCESS);

    // 遍历在线用户map，收集所有用户名，但排除目标客户端自己
    for (const auto& pair : m) {
        // 只添加已登录的用户（username不为空）且不是目标客户端自己
        if (!pair.second.username.empty() && pair.first != target_client) {
            pack << pair.second.username;
        }
    }

    // 发送在线列表到目标客户端
    pack >> target_client;
    cout << "已向客户端 " << target_client << " 发送在线用户列表" << endl;
}


