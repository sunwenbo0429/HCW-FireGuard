#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "MQTTClient.h"
#include <pthread.h>
#include "mqtt.h"
#include "parse_config.h"
#include "cJSON.h"

#define QOS 1
#define CLIENTID_PUB "LinuxToWin"
#define RECONNECT_DELAY 3  // 重连延迟（秒）



MQTTClient client;
char mqtt_uri[128] = {0};  // 保存MQTT服务器URI，用于重连

volatile MQTTClient_deliveryToken deliveredtoken;
char data[1024] = {0};//保存接收到的数据
int flags=0;//标志用于判断有没有新数据到达

// 重连成功回调函数指针
void (*reconnect_success_callback)(void) = NULL;


void delivered(void *context, MQTTClient_deliveryToken dt)
{
	//printf("Message with token value %d delivery confirmed\n", dt);
	deliveredtoken = dt;
}

int msgarrvd(void *context, char *topicName, int topicLen, MQTTClient_message *message)
{
	//订阅到的数据保存到数组data中
	memset(data,0,sizeof(data));//清空数据
	
	//安全地拷贝数据，防止缓冲区溢出
	int copy_len = message->payloadlen;
	if(copy_len >= sizeof(data)) {
		copy_len = sizeof(data) - 1; //留一个字节给\0
		printf("警告：接收到的MQTT消息过长(%d字节)，已截断到%d字节\n", message->payloadlen, copy_len);
	}
	
	memcpy(data, message->payload, copy_len);//拷贝数据到data中
	data[copy_len] = '\0'; //确保字符串正确终止
	
	flags = 1;//设置标志位,表示新的订阅数据到达
	MQTTClient_freeMessage(&message);//释放消息
	MQTTClient_free(topicName);//释放topicName
	return 1;
}

// 重连线程函数
void *mqtt_reconnect_thread(void *arg)
{
	pthread_detach(pthread_self()); // 分离线程，自动释放资源
	
	MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
	conn_opts.keepAliveInterval = 20;
	conn_opts.cleansession = 1;
	
	int rc;
	int retry_count = 0;
	
	while(1) {
		retry_count++;
		printf("[MQTT] 第 %d 次尝试重连到 %s...\n", retry_count, mqtt_uri);
		
		rc = MQTTClient_connect(client, &conn_opts);
		if (rc == MQTTCLIENT_SUCCESS) {
			printf("[MQTT] 重连成功!\n");
			
			// 调用重连成功回调函数（如果已设置）
			if(reconnect_success_callback != NULL) {
				printf("[MQTT] 执行重连成功回调...\n");
				reconnect_success_callback();
			}
			
			break;
		}
		
		printf("[MQTT] 重连失败 (错误码: %d), %d 秒后重试...\n", rc, RECONNECT_DELAY);
		sleep(RECONNECT_DELAY);
	}
	
	return NULL;
}

void connlost(void *context, char *cause)
{
	printf("\n[MQTT] 连接断开\n");
	printf("[MQTT] 断开原因: %s\n", cause);
	printf("[MQTT] 启动后台重连线程...\n");
	
	// 在新线程中重连，不阻塞主线程
	pthread_t reconnect_tid;
	pthread_create(&reconnect_tid, NULL, mqtt_reconnect_thread, NULL);
}

int mqtt_publish(const char *topic, char *msg)
{
	MQTTClient_message pubmsg = MQTTClient_message_initializer;
	MQTTClient_deliveryToken token;
	pubmsg.payload = msg;
	pubmsg.payloadlen = (int)strlen(msg);
	pubmsg.qos = QOS;
	pubmsg.retained = 0;
	return MQTTClient_publishMessage(client, topic, &pubmsg, &token);
}

void exit_mqtt()
{
	int rc;
	if ((rc = MQTTClient_disconnect(client, 10000)) != MQTTCLIENT_SUCCESS)
		printf("Failed to disconnect, return code %d\n", rc);

	MQTTClient_destroy(&client);
}
int mqtt_subscribe(const char *topic)
{
	return MQTTClient_subscribe(client, topic, QOS);
}

// 设置重连成功回调函数
void mqtt_set_reconnect_callback(void (*callback)(void))
{
	reconnect_success_callback = callback;
}


int mqtt_init()
{
	//解析conf文件中服务器的IP和端口号
	GetProfileString(DEF_CONF_FILE,"mqtt","uri",mqtt_uri);
	printf("[MQTT] 读取配置: %s\n", mqtt_uri);
	
	//设置MQTT连接的参数
	MQTTClient_connectOptions conn_opts = MQTTClient_connectOptions_initializer;
	int rc;
	
	//创建一个用于连接服务器的MQTTClient对象
	MQTTClient_create(&client, mqtt_uri, CLIENTID_PUB, MQTTCLIENT_PERSISTENCE_NONE, NULL);
	conn_opts.keepAliveInterval = 20;
	conn_opts.cleansession = 1;
	
	//设置MQTT相关回调函数
	//connlost当连接丢失时会被自动调用
	//msgarrvd当接收到消息时会被自动调用
	//delivered当消息被成功发布时会被自动调用
	MQTTClient_setCallbacks(client, NULL, connlost, msgarrvd, delivered);
	
	//尝试连接MQTT服务器，最多尝试3次
	int retry_count = 0;
	int max_init_retries = 3;
	
	for(retry_count = 1; retry_count <= max_init_retries; retry_count++) {
		printf("[MQTT] 第 %d 次尝试连接到 %s...\n", retry_count, mqtt_uri);
		
		rc = MQTTClient_connect(client, &conn_opts);
		if (rc == MQTTCLIENT_SUCCESS) {
			printf("[MQTT] 连接成功!\n");
			return 0;
		}
		
		printf("[MQTT] 连接失败 (错误码: %d)\n", rc);
		if(retry_count < max_init_retries) {
			printf("[MQTT] %d 秒后重试...\n", RECONNECT_DELAY);
			sleep(RECONNECT_DELAY);
		}
	}
	
	// 初始连接失败，启动后台线程继续尝试
	printf("[MQTT] 初始连接失败，启动后台重连线程...\n");
	pthread_t reconnect_tid;
	pthread_create(&reconnect_tid, NULL, mqtt_reconnect_thread, NULL);
	
	return -1; // 表示初始连接未成功，但程序可以继续运行
}
