#include "usart.h"

uint8_t rx_buf[BUF_SIZE];		//接收缓冲区
uint8_t tx_buf[BUF_SIZE];		//发送缓冲区
buf_cb	u1_cb;			//数据包结构体

uint8_t u2_rx_buf[BUF_SIZE];	//接收缓冲区
uint8_t u2_tx_buf[BUF_SIZE];	//发送缓冲区
buf_cb	u2_cb;			//数据包结构体


/**	--------------------------------------
*	函数功能：	串口1初始化，配置串口空闲中断
*	参	数：	baudrate:波特率
*	返回值：		无
*	----------------------------------------
*/
void u1_init(uint32_t baudrate)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=	GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode=	GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1,ENABLE);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = baudrate;
	USART_InitStructure.USART_HardwareFlowControl= USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode=USART_Mode_Rx | USART_Mode_Tx;
	USART_InitStructure.USART_Parity=USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART1,&USART_InitStructure);

	USART_Cmd(USART1,ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel =USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd =ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	
	NVIC_Init(&NVIC_InitStructure);
	
	u1_cb_init();
	dma_init((uint32_t)u1_cb.rx_buf_in->start);
	
	USART_DMACmd(USART1,USART_DMAReq_Rx,ENABLE);
	//空闲中断配置（数据从有到无）
	USART_ITConfig(USART1,USART_IT_IDLE,ENABLE);
	
}


//4g
void u2_init(uint32_t baudrate)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=	GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode=	GPIO_Mode_IN_FLOATING;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);
	
	USART_InitTypeDef USART_InitStructure;
	USART_InitStructure.USART_BaudRate = baudrate;
	USART_InitStructure.USART_HardwareFlowControl= USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode=USART_Mode_Rx | USART_Mode_Tx;
	USART_InitStructure.USART_Parity=USART_Parity_No;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART2,&USART_InitStructure);

	USART_Cmd(USART2,ENABLE);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel =USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd =ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&NVIC_InitStructure);
	
	u2_cb_init();
	dma_cat1_init((uint32_t)u2_cb.rx_buf_in->start);
	
	USART_DMACmd(USART2,USART_DMAReq_Rx,ENABLE);
	//空闲中断配置（数据从有到无）
	USART_ITConfig(USART2,USART_IT_IDLE,ENABLE);
	
}

/**	--------------------------------------
*	函数功能：	DMA初始化，
*	参	数：	base：存放数据地址
*	返回值：		无
*	----------------------------------------
*/
void dma_init(uint32_t base)
{
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
	
	DMA_InitTypeDef DMA_InitStructure;
	//dma缓冲大小（即发送字节总数）
	DMA_InitStructure.DMA_BufferSize = RX_MAX_SIZE + 1;
	
	
	//传输方向
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
	//是否为内存到内存（如果是，自动发送数据，软件触发）
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
	
	
	//内存地址
	DMA_InitStructure.DMA_MemoryBaseAddr = base;
	//内存一次传输的字字节数
	DMA_InitStructure.DMA_MemoryDataSize =	DMA_MemoryDataSize_Byte ;
	//内存地址自增
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	
	
	///外设基地址
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&(USART1->DR);
	//传输字节数量
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	//地址不自增
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	
	
	//普通模式，只转运一次
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
	//转运优先级
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium;
	
	
	DMA_Init(DMA1_Channel5,&DMA_InitStructure);
	DMA_Cmd(DMA1_Channel5,ENABLE);
	
}


//4g
void dma_cat1_init(uint32_t base)
{
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1,ENABLE);
	
	DMA_InitTypeDef DMA_InitStructure;
	//dma缓冲大小
	DMA_InitStructure.DMA_BufferSize = RX_MAX_SIZE + 1;
	
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
	
	//内存地址
	DMA_InitStructure.DMA_MemoryBaseAddr = base;
	//内存一次传输的字字节数
	DMA_InitStructure.DMA_MemoryDataSize =	DMA_MemoryDataSize_Byte ;
	//内存地址自增
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	//普通模式，只转运一次
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
	
	///外设基地址
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&(USART2->DR);
	//传输字节数量
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	//地址不自增
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	
	//转运优先级
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium;
	
	DMA_Init(DMA1_Channel6,&DMA_InitStructure);
	DMA_Cmd(DMA1_Channel6,ENABLE);
	

}


/**	--------------------------------------
*	函数功能：	数据缓冲区的初始化
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void u1_cb_init(void)
{
	//数据包的存入位置为第一个数据包进入的位置
	u1_cb.rx_buf_in = &u1_cb.rx_data[0];
	//数据包的输出位置为第一个数据包的位置
	u1_cb.rx_buf_out = &u1_cb.rx_data[0];
	//数据包的结束位置
	u1_cb.rx_buf_end = &u1_cb.rx_data[NUM-1];

	//数据包的存入位置的时开始地址
	u1_cb.rx_buf_in->start = rx_buf;
	//当前数据的数量
	u1_cb.rx_count = 0;
}

//4g
void u2_cb_init(void)
{
	//数据包的存入位置为第一个数据包进入的位置
	u2_cb.rx_buf_in = &u2_cb.rx_data[0];
	//数据包的输出位置为第一个数据包的位置
	u2_cb.rx_buf_out = &u2_cb.rx_data[0];
	//数据包的结束位置
	u2_cb.rx_buf_end = &u2_cb.rx_data[NUM-1];

	//数据包的存入位置的时开始地址
	u2_cb.rx_buf_in->start = u2_rx_buf;
	//当前数据的数量
	u2_cb.rx_count = 0;
}


/**	--------------------------------------
*	函数功能：	串口1的中断服务函数，空闲中断
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void USART1_IRQHandler(void)
{	
	//清除标志位步骤:1.读取标志位，2.获取接收数据,3.清除标志位
	if(USART_GetITStatus(USART1,USART_IT_IDLE) !=0 )
	{
		USART_GetFlagStatus(USART1,USART_FLAG_IDLE);
		USART_ReceiveData(USART1);
		USART_ClearFlag(USART1,USART_FLAG_IDLE);
		
		
		//当前数据包的数据数量 = 总共转发数量 - dma剩余转发数量 
		u1_cb.rx_count += (RX_MAX_SIZE + 1 ) - DMA_GetCurrDataCounter(DMA1_Channel5);
		
		//结束指针
		u1_cb.rx_buf_in->end = &rx_buf[u1_cb.rx_count-1];
		//跳转下一个
		u1_cb.rx_buf_in++;
		
		//缓冲区满			*********************************（小漏洞，end只是指向最后一个包的起始位置）
		if(u1_cb.rx_buf_in == u1_cb.rx_buf_end)
		{	
			u1_cb.rx_buf_in = &u1_cb.rx_data[0];
		}
		//如果缓冲区剩余空间够
		if(BUF_SIZE - u1_cb.rx_count >=  RX_MAX_SIZE)
		{
			//进入下一次存储
			u1_cb.rx_buf_in->start = &rx_buf[u1_cb.rx_count];
		}
		else
		{
			//不够就开头
			u1_cb.rx_buf_in->start = rx_buf;
			u1_cb.rx_count = 0;
		}

		DMA_Cmd(DMA1_Channel5,DISABLE);
		DMA_SetCurrDataCounter(DMA1_Channel5,RX_MAX_SIZE+1);
		DMA1_Channel5->CMAR = (uint32_t)u1_cb.rx_buf_in->start;
		DMA_Cmd(DMA1_Channel5,ENABLE);
		
	}
}



/**	--------------------------------------
*	函数功能：	串口2的中断服务函数，空闲中断
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void USART2_IRQHandler(void)
{	
	
	//清除标志位步骤:1.读取标志位，2.获取接收数据,3.清除标志位
	if(USART_GetITStatus(USART2,USART_IT_IDLE) !=0 )
	{
		
		USART_GetFlagStatus(USART2,USART_FLAG_IDLE);
		USART_ReceiveData(USART2);
		USART_ClearFlag(USART2,USART_FLAG_IDLE);
	
		//最大转发 - dma剩余转发 等于  当前数据包的数据数量
		u2_cb.rx_count += (RX_MAX_SIZE + 1 ) - DMA_GetCurrDataCounter(DMA1_Channel6);
		
		//结束指针
		u2_cb.rx_buf_in->end = &u2_rx_buf[u2_cb.rx_count-1];
		
		//跳转下一个
		u2_cb.rx_buf_in++;
		
		
		//缓冲区满
		if(u2_cb.rx_buf_in == u2_cb.rx_buf_end)
		{	
			u2_cb.rx_buf_in = &u2_cb.rx_data[0];
		}
		//如果缓冲区剩余空间够
		if(BUF_SIZE - u2_cb.rx_count >=  RX_MAX_SIZE)
		{
			//进入下一次存储
			u2_cb.rx_buf_in->start = &u2_rx_buf[u2_cb.rx_count];
		}
		else
		{
			//不够就开头
			u2_cb.rx_buf_in->start = u2_rx_buf;
			u2_cb.rx_count = 0;
		}

		DMA_Cmd(DMA1_Channel6,DISABLE);
		DMA_SetCurrDataCounter(DMA1_Channel6,RX_MAX_SIZE+1);
		DMA1_Channel6->CMAR = (uint32_t)u2_cb.rx_buf_in->start; 
		DMA_Cmd(DMA1_Channel6,ENABLE);
		
	}
	
	
}


/**	--------------------------------------
*	函数功能：	串口1重定向函数
*	参	数：	format：数据格式，...：可变参数
*	返回值：		无
*	----------------------------------------
*/
void usart_printf(char *format,...)
{
	va_list listdata;
	va_start(listdata,format);
	vsprintf((char *)tx_buf,format,listdata);
	va_end(listdata);
	
	uint16_t i;
	for(i =0;i<strlen(((const char *)tx_buf));i++)
	{
		while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) != 1 ) ;
		
		USART_SendData(USART1,tx_buf[i]);
		
	}
	
	while(USART_GetFlagStatus(USART1,USART_FLAG_TXE) != 1 ) ;

}


/**	--------------------------------------
*	函数功能：	串口2重定向函数
*	参	数：	format：数据格式，...：可变参数
*	返回值：		无
*	----------------------------------------
*/
void usart2_printf(char *format,...)
{
	va_list listdata;
	va_start(listdata,format);
	vsprintf((char *)u2_tx_buf,format,listdata);
	va_end(listdata);
	
	uint16_t i;
	for(i =0;i<strlen(((const char *)u2_tx_buf));i++)
	{
		while(USART_GetFlagStatus(USART2,USART_FLAG_TXE) != 1 ) ;
		
		USART_SendData(USART2,u2_tx_buf[i]);
		
	}
	
	while(USART_GetFlagStatus(USART2,USART_FLAG_TXE) != 1 ) ;

}



/**	--------------------------------------
*	函数功能：	串口1，测试函数
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void usart_test(void)
{
	
	//如果有缓冲数据
	if(u1_cb.rx_buf_out != u1_cb.rx_buf_in )
	{
		usart_printf("本次接收了%d位数据\r\n",u1_cb.rx_buf_out->end - u1_cb.rx_buf_out->start +1);
		
		uint16_t i;
		
		uint16_t len = u1_cb.rx_buf_out->end - u1_cb.rx_buf_out->start +1;
		
		for(i=0;i<len;i++)
		{
			usart_printf("%c",u1_cb.rx_buf_out->start[i]);
		}
		
		usart_printf("\r\n\r\n");
		
		u1_cb.rx_buf_out++;
		
		//缓冲区满
		if(u1_cb.rx_buf_out == u1_cb.rx_buf_end)
		{	
			u1_cb.rx_buf_out = &u1_cb.rx_data[0];
		}
			
	}
}

