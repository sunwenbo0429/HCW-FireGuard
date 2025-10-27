#include "wifi.h"
#include "cmsis_os2.h"  // For osDelay() - RTOS delay function

// AT指令的发送
// 参数1: AT命令    参数2: 超时计时 
uint32_t wifi_config(char *cmd,uint16_t time)
{
	  // 把AT命令发送到串口5
     u5_printf("%s\r\n",cmd);
	 u1_printf("[WiFi DEBUG] Sent: %s\r\n", cmd);
	 u1_printf("[WiFi DEBUG] Waiting for response...\r\n");

	while(time--)
	{
	   if(strstr((char *)RecvBuf5,"OK")!= NULL)
	   {
	       u1_printf("[WiFi DEBUG] Received OK! Remaining time=%d\r\n", time);
	       break;
	   }
	   
	   // Print debug info every 20 iterations (once per second)
	   if(time % 20 == 0)
	   {
		   u1_printf("time:%d, RecvBuf5 length=%d\n", time, strlen((char *)RecvBuf5));
		   if(strlen((char *)RecvBuf5) > 0)
		   {
			   u1_printf("[WiFi DEBUG] RecvBuf5 content: %s\r\n", (char *)RecvBuf5);
		   }
	   }
	   osDelay(50);  // Use osDelay in RTOS task
     }
	 
	 // Print final buffer content if timeout
	 if(time == 0 && strlen((char *)RecvBuf5) > 0)
	 {
		 u1_printf("[WiFi DEBUG] TIMEOUT! Final RecvBuf5: %s\r\n", (char *)RecvBuf5);
	 }
	 
	 memset(RecvBuf5,0,sizeof(RecvBuf5));
	 
	 // 如果检测到OK, 则返回0 表示成功
	 if(time > 0)
	 {
	    return 0;
	 }
	 else  // 未检测到OK, 返回-1, 表示失败
	 {
	    u1_printf("[WiFi ERROR] Command failed: %s\r\n", cmd);
	    return -1;
	 }	 
}

// WiFi连接
uint32_t wifi_connect(char * ssid,char * password)
{
     u5_printf("AT+CWJAP=\"%s\",\"%s\"\r\n",ssid,password);
	 u1_printf("[WiFi DEBUG] Connecting to AP: %s\r\n", ssid);
	 uint16_t time = 300;
	 uint16_t i = 0;
	 while(time--)
	 {
	     if(strstr((char *)RecvBuf5,"OK") != NULL)
		 {
		    u1_printf("[WiFi DEBUG] AP Connected! Remaining time=%d\r\n", time);
		    break;
		 }
		 if(i % 10 == 0)  // Print every second
		 {
			 u1_printf("wifi connect.......%d (RecvBuf5 len=%d)\n",i, strlen((char *)RecvBuf5));
		 }
		 i++;
		 osDelay(100);  // Use osDelay in RTOS task
	 }
	 
	 // Print buffer content if timeout
	 if(time == 0 && strlen((char *)RecvBuf5) > 0)
	 {
		 u1_printf("[WiFi DEBUG] AP Connect TIMEOUT! RecvBuf5: %s\r\n", (char *)RecvBuf5);
	 }
	 
	  memset(RecvBuf5,0,sizeof(RecvBuf5));
	  // 如果检测到OK, 则返回0 表示成功
	 if(time > 0)
	 {
	    return 0;
	 }
	 else  // 未检测到OK, 返回-1, 表示失败
	 {
	    u1_printf("[WiFi ERROR] AP connect failed!\r\n");
	    return -1;
	 }	
}

// 连接TCP服务器
uint32_t wifi_connecTCP(char *IP,int Port)
{
     u5_printf("AT+CIPSTART=\"TCP\",\"%s\",%d\r\n",IP,Port);
	 u1_printf("[WiFi DEBUG] Connecting to TCP %s:%d\r\n", IP, Port);
	  uint16_t time = 70;
	  uint16_t i = 0;
	 while(time--)
	 {
		 if(strstr((char *)RecvBuf5,"OK") != NULL)
		 {
		     u1_printf("[WiFi DEBUG] TCP Connected! Remaining time=%d\r\n", time);
		     break;
		 }
		 if(i % 5 == 0)  // Print every 500ms
		 {
			 u1_printf("TCP connect.......%d (RecvBuf5 len=%d)\n",i, strlen((char *)RecvBuf5));
		 }
		 i++;
	     osDelay(100);  // Use osDelay in RTOS task
	 }
	 
	 // Print buffer content if timeout
	 if(time == 0 && strlen((char *)RecvBuf5) > 0)
	 {
		 u1_printf("[WiFi DEBUG] TCP Connect TIMEOUT! RecvBuf5: %s\r\n", (char *)RecvBuf5);
	 }
	 
	 	  // 如果检测到OK, 则返回0 表示成功
	 if(time > 0)
	 {
	    return 0;
	 }
	 else  // 未检测到OK, 返回-1, 表示失败
	 {
	    u1_printf("[WiFi ERROR] TCP connect failed!\r\n");
	    return -1;
	 }
}

uint32_t TCP_send(char *data)
{
	 u5_printf("%s",data);
	 return 0;
}
