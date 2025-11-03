#include "iic.h"

/**	--------------------------------------
*	函数功能：	软件模拟IIC协议
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void iic_init()
{
	//使能GPIOB时钟
	RCC_APB2PeriphClockCmd(IIC_GPIO_CLK,ENABLE);

	//使用开漏输出模式
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD ; 
	GPIO_InitStructure.GPIO_Pin  = SDA_Pin | SCL_Pin;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
		
	GPIO_Init(IIC_GPIO_PORT,&GPIO_InitStructure);
	
	//初始状态
	SCL_H;
	SDA_H;
	
}


/**	--------------------------------------
*	函数功能：	IIC开始信号
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void iic_start(void)
{
		
	SCL_H;	//初始状态
	SDA_H;	//初始状态
	
	Delay_us(2);
	
	SDA_L;		//数据线先拉低
	SCL_L;		//时钟线后拉低
}



/**	--------------------------------------
*	函数功能：	IIC结束信号
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void iic_stop(void)
{
	
	SDA_L;
	SCL_H;
	
	Delay_us(2);
	
	//结束信号
	SDA_H;
}


/**	--------------------------------------
*	函数功能：	IIC发送一个字节
*	参	数：	byte：要发送的字节
*	返回值：		无
*	----------------------------------------
*/
void iic_send_byte(uint8_t byte)
{
	
	uint8_t i;
	for(i=0;i<8;i++)
	{
		
		if(  byte & (0x80>>i)  )
			SDA_H;
		else
			SDA_L;
		
		Delay_us(2);
		
		//高电平发送
		SCL_H;
		Delay_us(2);
		
		//低电平准备数据
		SCL_L;
		Delay_us(2);
	}
	
}


/**	--------------------------------------
*	函数功能：	IIC接收应答位
*	参	数：	无
*	返回值：		ackbit:接收到的应答位
*	----------------------------------------
*/
uint8_t iic_wait_ack()
{
	
	uint8_t ackbit;
	SDA_H;
	Delay_us(2);
	SCL_H;
	
	ackbit = READ_SDA;
	
	SCL_L;
	
	return ackbit;
}


/**	--------------------------------------
*	函数功能：	IIC接收一个字节
*	参	数：	ack：用于控制是否发送应答信号
*	返回值：		read：接收到的字节
*	----------------------------------------
*/
uint8_t iic_recv_byte(uint8_t ack)
{
	
	int8_t i;
	
	uint8_t read=0;
	
	for(i=7;i>=0;i--)
	{
		//从机准备数据
		SCL_L;
		Delay_us(2);
		//获取数据
		SCL_H;
		
		if(READ_SDA)
			read |=	 (1<<i) ;
		else
			read &= ~(0 <<i);
		Delay_us(2);
	}
	
	//结束数据的接收
	SCL_L;
	Delay_us(2);
	
	//需要应答
	if(ack)
	{
		//应答信号
		SDA_L;
		//发送数据
		SCL_H;
		Delay_us(2);
		
		//结束ACK
		SCL_L;
		//释放数据线
		SDA_H;
		Delay_us(2);
	}
	else
	{
		//不发送应答信号
		SDA_H;
		//从机接收数据
		SCL_H;
		Delay_us(2);
		
		//结束当前操作
		SCL_L;
		Delay_us(2);
	}
	
	return read;
}


