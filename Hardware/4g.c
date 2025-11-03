#include "4g.h"


/**	--------------------------------------
*	函数功能：	4g模块初始化和复位
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void cat1_init(void)
{
	usart_printf("4G模块复位中，请等待.....\r\n");

	usart2_printf("AT+RSTSET\r\n");
	
}


/**	--------------------------------------
*	函数功能：	BootLoader事件选择
*	参	数：	data：匹配事件的数据，data_len：数据长度
*	返回值：		无
*	----------------------------------------
*/
void cat1_Event(uint8_t *data,uint16_t data_len)
{

		//设定复位操作
		if((data_len == 5)&&(memcmp(data,"reset",5)==0))
		{	
			usart_printf("4G模块复位成功，准备退出透传模式\r\n");
			//跟4g模块通信，关闭透传模式，开启指令传输
			usart2_printf("+++\r\n");
		}
		//回应信号
		if((data_len == 2)&&(memcmp(data,"OK",2)==0))
		{	
			usart_printf("接收欧克\r\n");
			//4g模块会发送一个字符‘a’，单片机3秒之内需要回复‘a’
			//usart_printf("a");
		}
		//4g模块发送，表示开始at指令的接收
		if((data_len == 5)&&(memcmp(data,"+ok\r\n",1)==0))
		{	
			usart_printf("\r\n4G模块退出透传模式成功\r\n");
			//4g模块会发送一个字符‘a’
			BootLoader_info();
		}	
	
		
}


/**	--------------------------------------
*	函数功能：	4g模块菜单
*	参	数：		无
*	返回值：		无
*	----------------------------------------
*/
void cat1_info(void)
{
	usart_printf("\r\n");
	usart_printf("[0]退出\r\n");
	usart_printf("[1]测试\r\n");
	usart_printf("[2]MQTT配置\r\n");
	usart_printf("[3]TCP连接\r\n");
	usart_printf("[4]connect连接\r\n");
	usart_printf("[5]发布消息\r\n");
	usart_printf("[6]发布定长消息\r\n");
	usart_printf("[7]订阅主题\r\n");
	usart_printf("[8]取消订阅主题\r\n");
	usart_printf("[9]打印订阅消息\r\n");
}



/**	--------------------------------------
*	函数功能：	4g模块事件
*	参	数：		data;数据，data_len:数据长度
*	返回值：		无
*	----------------------------------------
*/
void cat1_event(uint8_t *data,uint16_t data_len)
{
	//int temp;
	
	//如果没有事件标志位
	if(boot_flag & TALK_4G_FLAG)
	{
		if((data_len == 1)&&(data[0]=='1'))
		{
			usart2_printf("AT\r\n");
			usart_printf("\r\n send ok \r\n");
		}
		else if((data_len == 1)&&(data[0]=='2'))
		{
			//
			usart2_printf("AT+MCONFIG=<clientid>[,<username>,<password>[,<will_qos>,<will_retain>,<will_topic>,<will_message>]]\r\n");
			
		
		}
		else if((data_len == 1)&&(data[0]=='3'))
		{
			usart2_printf("AT+MIPSTART=<svraddr>,<port>");
			
		}
		else if((data_len == 1)&&(data[0]=='4'))
		{
			usart2_printf("AT+MCONNECT=<clean_session>,<keepalive>");
			
		}
		else if((data_len == 1)&&(data[0]=='5'))
		{
			usart2_printf("AT+MPUB=<topic>,<qos>,<retain>,<message>");
			
		}
		else if((data_len == 1)&&(data[0]=='6'))
		{
			usart2_printf("AT+MPUBEX=<topic>,<qos>,<retain>,[len]");
			
		}
		else if((data_len == 1)&&(data[0]=='7'))
		{
			
		}
		else if((data_len == 1)&&(data[0]=='8'))
		{
			
		}
		else if((data_len == 1)&&(data[0]=='9'))
		{
			
		}
		else if((data_len == 1)&&(data[0]=='0'))
		{
				boot_flag &= ~TALK_4G_FLAG;
				usart_printf("退出成功\r\n");
				BootLoader_info();
		}
	}
	
}
