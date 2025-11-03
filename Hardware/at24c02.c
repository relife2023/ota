#include "at24c02.h"


/**	--------------------------------------
*	函数功能：	at24c02，写一个字节
*	参	数：	addr：要写入的地址，data：要写入的字节
*	返回值：		正常发送返回0
*	----------------------------------------
*/
uint8_t at24c02_write_byte(uint8_t addr,uint8_t data)
{
	iic_start();
	
	iic_send_byte(AT24_W);	
	if(iic_wait_ack())	return 1;
		
	iic_send_byte(addr);	
	if(iic_wait_ack())	return 2;
	
	iic_send_byte(data);	
	if(iic_wait_ack())	return 3;
	
	iic_stop();

	return 0;
}

/**	--------------------------------------
*	函数功能：	at24c02，写一页（16字节）
*	参	数：	addr：起始地址，data：要发送的数据缓冲区
*	返回值：		正常执行完返回0
*	----------------------------------------
*/
uint8_t at24c02_write_page(uint8_t addr,uint8_t *data)
{
	
	iic_start();
	
	iic_send_byte(AT24_W);	
	if(iic_wait_ack())	return 1;
		
	iic_send_byte(addr);	
	if(iic_wait_ack())	return 2;
	
	uint8_t i= 0;
	for(i =0 ;i<16; i++)
	{
		iic_send_byte(data[i]);	
		if(iic_wait_ack())	return 3+i;
		
	}
	
	iic_stop();
	Delay_ms(10);
	return 0;
	
}

/**	--------------------------------------
*	函数功能：	at24c02，指定地址读多个字节
*	参	数：	addr：起始地址，data：接收数据的缓冲区，len：读取字节长度
*	返回值：		正常执行完返回0
*	----------------------------------------
*/
uint8_t at24_read_data(uint8_t addr,uint8_t *data,uint16_t len)
{
	
	iic_start();
	
	iic_send_byte(AT24_W);	
	if(iic_wait_ack())	return 1;
	
	iic_send_byte(addr);	
	if(iic_wait_ack())	return 2;

	iic_start();
	
	iic_send_byte(AT24_R);	
	if(iic_wait_ack())	return 3;
		
	uint8_t i;
	for(i =0;i<len-1;i++)
	{
			data[i] = iic_recv_byte(1);		//如果需要继续读取字节，需要发送应答位1
	}
	data[len - 1] =iic_recv_byte(0);	//读取最后一个字节，需要发送应答位0
	
	iic_stop();			
	
	return 0;
	
}


/**	--------------------------------------
*	函数功能：	at24c02，写入结构体信息
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void at24c02_write_ota_info(void)
{
	uint8_t i;			//用于循环
	uint8_t *ptr	= (uint8_t *)&ota_info;	//指定结构体
	
	for(i=0; i<(OTA_INFOCB_SIZE) ; i++)		
	{
		at24c02_write_byte(i,*(ptr + i));	//每次写一个字节，（页写函数有bug）
		Delay_ms(10);
	}
	
}

/**	--------------------------------------
*	函数功能：	at24c02，读取结构体信息
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void at24c02_read_ota_info(void)
{
	memset(&ota_info,0,OTA_INFOCB_SIZE);	//重置结构体
	
	at24_read_data(0,(uint8_t *)&ota_info,OTA_INFOCB_SIZE);	//读取结构体信息
}


/**	--------------------------------------
*	函数功能：	at24c02，测试程序
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void at24c02_test(void)
{
	
  uint8_t data[256];
	uint16_t i=0;
	for(i = 0 ; i<256 ; i++)
	{
		at24c02_write_byte(i,0x00);
		Delay_ms(6);
	}
	Delay_s(1);
	
	
	at24_read_data(0,data,255);
	
	
	for(i = 0;i<256;i++)
	{
		usart_printf("%d %d %x\r\n",i,data[i],data[i]);
		Delay_ms(2);
	}
	
 }
