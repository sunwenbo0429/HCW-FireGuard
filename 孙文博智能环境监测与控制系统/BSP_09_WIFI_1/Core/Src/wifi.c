#include "wifi.h"
#include "main.h"
extern volatile int u5_rx_flag;
//ATÖ¸ÁîµÄ·¢ËÍ
//²ÎÊı1: ATÃüÁî    ²ÎÊı2: ³¬Ê±¼ì²â 
uint32_t wifi_config(char *cmd,uint16_t time)
{
	//½«ATÃüÁî·¢ËÍµ½´®¿Ú5
//  u5_printf("%s\r\n",cmd);

//	while(time--)
//	{
//		if(u5_rx_flag == 1)
//		{
//			u1_printf("recv_buf:%s\n", RecvBuf);
//			memset(RecvBuf, 0, sizeof(RecvBuf));
//			u5_rx_flag = 0;
//		}
//	   if(strstr((char *)RecvBuf,"OK")!= NULL)
//	   {
//			 // u1_printf("buf:%s\n", RecvBuf);
//			 u1_printf("%s success...\n", cmd);
//	     break;
//	   }
//		 // u1_printf("time:%d\n", time);
//	   HAL_Delay(1000);
//     }
//	 // memset(RecvBuf,0,sizeof(RecvBuf));
//	 
//	 //Èç¹û¼ì²âµ½OK, Ôò·µ»Ø0 ±íÊ¾³É¹¦
//	 if(time > 0)
//	 {
//	    return 0;
//	 }
//	 else  //Î´¼ì²âµ½OK, ·µ»Ø-1, ±íÊ¾Ê§°Ü
//	 {
//	    return -1;
//	 }	 
	int flag=0;
	
	u5_printf("%s\r\n", cmd);
	while(time--)
	{
		
		if(u5_rx_flag == 1)
		{
			u1_printf("%s:recv_buf:%s\n", cmd, RecvBuf);
			if(strstr((char *)RecvBuf, "OK") != NULL)
			{
				u1_printf("%s success...\n", cmd);
				flag = 1;
				u5_rx_flag = 0;
				break;
			}
			u5_rx_flag = 0;
			
		}
		HAL_Delay(1);
	}
	memset(RecvBuf, 0, sizeof(RecvBuf));
	if(flag == 1)
		return 0;
	else
		return -1;
}

//wifiè¿æ¥
uint32_t wifi_connect(char * ssid,char * password)
{
	int flag=0;
	u5_printf("AT+CWJAP=\"%s\",\"%s\"\r\n",ssid,password);
	uint16_t time = 300;
	uint16_t i = 0;
	while(time--)
	{
		if(u5_rx_flag == 1)
		{
			u1_printf("AT+CWJAP:recv_buf:%s\n", RecvBuf);
			if(strstr((char *)RecvBuf, "OK") != NULL)
			{
				u1_printf("AT+CWJAP success...\n");
				flag = 1;
				u5_rx_flag = 0;
				break;
			}
			u5_rx_flag = 0;
		}
		HAL_Delay(1000);
	 }
	 memset(RecvBuf,0,sizeof(RecvBuf));
	  //Èç¹û¼ì²âµ½OK, Ôò·µ»Ø0 ±íÊ¾³É¹¦
	 if(flag == 1)
	 {
	    return 0;
	 }
	 else  //Î´¼ì²âµ½OK, ·µ»Ø-1, ±íÊ¾Ê§°Ü
	 {
	    return -1;
	 }	
}
//è®¾ç½®MQTTçš„ç”¨æˆ·åå’Œå¯†ç 
uint32_t wifi_setMQTT()
{
	int flag=0;
	//u5_printf("AT+CIPSTART=\"TCP\",\"%s\",%d\r\n",IP,Port);
	u5_printf("AT+MQTTUSERCFG=0,1,\"client001\",\"admin\",\"admin\",0,0,\"\"\r\n");
	uint16_t time = 300;
	uint16_t i = 0;
	while(time--)
	{
		if(u5_rx_flag == 1)
		{
			u1_printf("AT+MQTTUSERCFG:recv_buf:%s\n", RecvBuf);
			if(strstr((char *)RecvBuf, "OK") != NULL)
			{
				u1_printf("AT+MQTTUSERCFG success...\n");
				u5_rx_flag = 0;
				flag = 1;
				break;
			}
			u5_rx_flag = 0;
		}
		HAL_Delay(1000);
	 }
		memset(RecvBuf, 0, sizeof(RecvBuf));
	 //È§Â¹Ã»Â¼ì²¢ÂµÂ½OK, Ô²Â·ÂµÂ»Ø° Â±íŠ¾Â³É¹Â¦
	 if(flag == 1)
	 {
	    return 0;
	 }
	 else  //Î´Â¼ì²¢ÂµÂ½OK, Â·ÂµÂ»Ø­1, Â±íŠ¾Ê§Â°Ü
	 {
	    return -1;
	 }
}
//è¿æ¥MQTTå…¬æœ‰äº‘æœåŠ¡å™¨
uint32_t wifi_connecMQTT(char *IP,int Port)
{
	int flag=0;
	//u5_printf("AT+CIPSTART=\"TCP\",\"%s\",%d\r\n",IP,Port);
	//u5_printf("AT+MQTTCONN=0,\"%s\",%d,0,30\r\n", IP, Port);
	u5_printf("AT+MQTTCONN=0,\"%s\",%d,0\r\n",IP,Port);
	uint16_t time = 300;
	uint16_t i = 0;
	while(time--)
	{
		if(u5_rx_flag == 1)
		{
			u1_printf("AT+MQTTCONN:recv_buf:%s\n", RecvBuf);
			if(strstr((char *)RecvBuf, "OK") != NULL)
			{
				u1_printf("AT+MQTTCONN success...\n");
				u5_rx_flag = 0;
				flag = 1;
				break;
			}
			u5_rx_flag = 0;
		}
		HAL_Delay(1000);
	 }
		memset(RecvBuf, 0, sizeof(RecvBuf));
	 //Èç¹û¼ì²âµ½OK, Ôò·µ»Ø0 ±íÊ¾³É¹¦
	 if(flag == 1)
	 {
	    return 0;
	 }
	 else  //Î´¼ì²âµ½OK, ·µ»Ø-1, ±íÊ¾Ê§°Ü
	 {
	    return -1;
	 }
}
//MQTTå‘å¸ƒä¿¡æ¯çš„å‡½æ•°
uint16_t MQTTsend(char* title,char* key,float value)
{
	if(strcmp((char*)RecvBuf,"")==0){
	int flag=0;
	//u5_printf("AT+CIPSTART=\"TCP\",\"%s\",%d\r\n",IP,Port);
	//u5_printf("AT+MQTTPUB=0,\"%s\",\"{\\\"%s\\\":%.2f}\",1,0\r\n",title,key,value);
	u5_printf("AT+MQTTPUB=0,\"%s\",\"{\\\"%s\\\":%.2f}\",1,0\r\n",title,key,value); 
	//u5_printf("AT+MQTTPUB=0,\"%s\",\"{\\\"%s\\\":%.2f}\",1,0\r\n",title,key,value);
	//u5_printf("AT+MQTTPUB=0,\"%s\",%.2f,1,0\r\n",title,value);
	uint16_t time = 300;
	uint16_t i = 0;
	while(time--)
	{
		if(u5_rx_flag == 1)
		{
			u1_printf("AT+MQTTPUB:recv_buf:%s\n", RecvBuf);
			if(strstr((char *)RecvBuf, "OK") != NULL)
			{
				u1_printf("AT+MQTTPUB success...\n");
				u5_rx_flag = 0;
				//memset(RecvBuf, 0, sizeof(RecvBuf));// //
				flag = 1;
				break;
			}
			u5_rx_flag = 0;
		}
		HAL_Delay(100);
	 }
		memset(RecvBuf, 0, sizeof(RecvBuf));
	 //È§Â¹Ã»Â¼ì²¢ÂµÂ½OK, Ô²Â·ÂµÂ»Ø° Â±íŠ¾Â³É¹Â¦
	 if(flag == 1)
	 {
	    return 0;
	 }
	 else  //Î´Â¼ì²¢ÂµÂ½OK, Â·ÂµÂ»Ø­1, Â±íŠ¾Ê§Â°Ü
	 {
	    return -1;
	 }
 }
	return 0;
}
//MQTTè®¢é˜…çš„å‡½æ•°
uint16_t MQTTrecv(char* title)
{
	int flag=0;
	//u5_printf("AT+CIPSTART=\"TCP\",\"%s\",%d\r\n",IP,Port);
	u5_printf("AT+MQTTSUB=0,\"%s\",1\r\n", title);
	//u5_printf("AT+MQTTPUB=0,\"%s\",%.2f,1,0\r\n",title,value);
	uint16_t time = 300;
	uint16_t i = 0;
	while(time--)
	{
		if(u5_rx_flag == 1)
		{
			u1_printf("AT+MQTTSUB:recv_buf:%s\n", RecvBuf);
			if(strstr((char *)RecvBuf, "OK") != NULL)
			{
				u1_printf("AT+MQTTSUB success...\n");
				u5_rx_flag = 0;
				flag = 1;
				break;
			}
			u5_rx_flag = 0;
		}
		HAL_Delay(1000);
	 }
		memset(RecvBuf, 0, sizeof(RecvBuf));
	 //È§Â¹Ã»Â¼ì²¢ÂµÂ½OK, Ô²Â·ÂµÂ»Ø° Â±íŠ¾Â³É¹Â¦
	 if(flag == 1)
	 {
	    return 0;
	 }
	 else  //Î´Â¼ì²¢ÂµÂ½OK, Â·ÂµÂ»Ø­1, Â±íŠ¾Ê§Â°Ü
	 {
	    return -1;
	 }
}


uint32_t TCP_send(char *data)
{
   u5_printf("%s",data);
	return 0;
}