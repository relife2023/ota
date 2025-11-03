#include "w25q64.h"


//DI 	MOSI		DO MISO
//128块，一块16扇区，一扇区16页，一页256字节
//一块64k

/**	--------------------------------------
*	函数功能：	w25q64，初始化
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void w25q64_init(void)
{
	RCC_APB2PeriphClockCmd(SPI_GPIO_CLK,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Pin = SPI_CS;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(SPI_GPIO_PORT,&GPIO_InitStructure);
	
	CS_DISABLE;				
	my_spi_init();		//spi初始化
	
}


/**	--------------------------------------
*	函数功能：	w25q64，等待忙状态
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void w25q64_wait_busy(void)
{
	uint8_t ret;
	
	do
	{
		CS_ENABLE;		
			
		spi_send_read_byte(0x05);			//读寄存器指令
		
		ret = spi_send_read_byte(0xff);	//获取从机状态
		
		CS_DISABLE;
		
	}while( (ret & 0x01) == 0x01 );	//如果从机状态不为0，则一直等待	
		
	
	
}


/**	--------------------------------------
*	函数功能：	w25q64，写使能
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void w25q64_write_enable(void)
{
	w25q64_wait_busy();
	
	CS_ENABLE;
	
	spi_send_read_byte(0x06);	//写使能指令
	
	CS_DISABLE;
}

/**	--------------------------------------
*	函数功能：	w25q64，擦除一块（64KB）
*	参	数：	block：指定的块地址
*	返回值：		无
*	----------------------------------------
*/
void w25q64_erase64k(uint8_t block)
{
	uint8_t data[4];
	//块擦除
	data[0]= 0xD8;		//块擦除指令
	//地址
	data[1] = (block * 16 * 16 * 256 ) >>16;
	data[2] = (block * 16 * 16 * 256 ) >>8;
	data[3] = (block * 16 * 16 * 256 ) ;
	
	w25q64_wait_busy();		//等待忙
	
	w25q64_write_enable();	//写使能
	
	CS_ENABLE;	
	spi_write(data,4);		//交换数据
	CS_DISABLE;
	
	w25q64_wait_busy();		//等待忙（等待操作完成）
}


/**	--------------------------------------
*	函数功能：	w25q64，写一页（最小写单位）
*	参	数：	buf：存储数据缓冲区，pageNum：第几页
*	返回值：		无
*	----------------------------------------
*/
void w25q64_write_page(uint8_t *buf,uint16_t pageNum)
{
	uint8_t data[4];
	
	data[0]= 0x02;		//页编程指令
	
	//地址
	data[1] = (pageNum * 256 ) >>	16;
	data[2] = (pageNum * 256 ) >>	8;
	data[3] = (pageNum * 256 ) ;
	
	w25q64_wait_busy();
		
	w25q64_write_enable();

	CS_ENABLE;
	spi_write(data,4);
	
	spi_write(buf,256);
	
	CS_DISABLE;	
	
	w25q64_wait_busy();

}


/**	--------------------------------------
*	函数功能：	w25q64，读多个字节
*	参	数：	buf：存储数据缓冲区，addr：起始地址，len：读取字节的长度
*	返回值：		无
*	----------------------------------------
*/
void w25q64_read(uint8_t *buf,uint32_t addr,uint32_t len)
{
	uint8_t data[4];
	

	data[0]= 0x03;		//读一页
	
	//地址
	data[1] = addr >> 16;
	data[2] = addr >>8;
	data[3] = addr;
	
	w25q64_wait_busy();	
	
	CS_ENABLE;
	spi_write(data,4);
	
	spi_read(buf,len);
	
	CS_DISABLE;

}
	


/**	--------------------------------------
*	函数功能：	w25q64，测试函数
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void w25q64_test(void)
{
	w25q64_erase64k(0);
	
	uint8_t buf[256],buf2[256],buf3[256],buf4[256];
	uint8_t readbuf[1024];
	
	for(uint16_t i =0;i<256;i++)
	{
		buf[i] 	= i;
		buf2[i] = i;
		buf3[i] = i;
		buf4[i] = i;
	}
	
	
	w25q64_write_page(buf,0);
	
	w25q64_write_page(buf2,1);
	
	w25q64_write_page(buf3,2);
	
	w25q64_write_page(buf4,3);
	
	
	w25q64_read(readbuf,0,256);
	usart_printf("\n");
	for(uint16_t i =0;i<256;i++)
	{
		usart_printf("read:%d\t",readbuf[i]);
	}

	w25q64_read(&readbuf[256],256,256);
	usart_printf("\n");
	for(uint16_t i =256;i<512;i++)
	{
		usart_printf("read:%d\t",readbuf[i]);
	}

	w25q64_read(&readbuf[512],512,256);
	usart_printf("\n");
	for(uint16_t i =512;i<768;i++)
	{
		usart_printf("read:%d\t",readbuf[i]);
	}
	
	w25q64_read(&readbuf[768],768,256);

	usart_printf("\n");
	for(uint16_t i =768;i<1024;i++)
	{
		usart_printf("read:%d\t",readbuf[i]);
	}

}

