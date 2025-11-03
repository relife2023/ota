#include "spi.h"

//spi有四根数据线，片选，mosi，miso，clk
//mosi，clk需要使用复用输出模式，

#define SPI_GPIO_CLK		RCC_APB2Periph_GPIOA
#define SPI_GPIO_PORT		GPIOA
#define SPI_CLK					GPIO_Pin_5
#define SPI_MOSI				GPIO_Pin_7
#define SPI_MISO				GPIO_Pin_6



/**	--------------------------------------
*	函数功能：	SPI初始化
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void my_spi_init(void)
{
	RCC_APB2PeriphClockCmd(SPI_GPIO_CLK,ENABLE);
	GPIO_InitTypeDef GPIO_InitStructure;
	
	GPIO_InitStructure.GPIO_Pin = SPI_CLK | SPI_MOSI;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_AF_PP;
	GPIO_Init(SPI_GPIO_PORT,&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = SPI_MISO;
	GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_IPU;
	GPIO_Init(SPI_GPIO_PORT,&GPIO_InitStructure);
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1,ENABLE);
	
	SPI_InitTypeDef SPI_InitStructure;
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
	
	//四种模式 ，什么时候触发，高低电平触发
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;
	SPI_InitStructure.SPI_CPOL =	SPI_CPOL_Low ;
	
	SPI_InitStructure.SPI_CRCPolynomial =7 ;
	
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;
	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
	
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;
	SPI_Init(SPI1,&SPI_InitStructure);
	SPI_Cmd(SPI1,ENABLE);
}


/**	--------------------------------------
*	函数功能：	SPI发送/接收一个字节
*	参	数：	data：用于发送的数据
*	返回值：		read：接收到的数据
*	----------------------------------------
*/
uint8_t spi_send_read_byte(uint8_t data)
{
	while(SPI_I2S_GetFlagStatus(SPI1,SPI_I2S_FLAG_TXE) != SET ) ;
	
	SPI_I2S_SendData(SPI1,data);
	
	while(SPI_I2S_GetFlagStatus(SPI1,SPI_I2S_FLAG_RXNE) !=SET ) ;
	
	return SPI_I2S_ReceiveData(SPI1);

}


/**	--------------------------------------
*	函数功能：	SPI发送多个字节
*	参	数：	sendbuf：发送数据缓冲区，datalen：要发送的字节长度
*	返回值：		无
*	----------------------------------------
*/
void spi_write(uint8_t *sendbuf,uint16_t datalen)
{
	uint16_t i;
	for(i=0;i<datalen;i++)
	{
		spi_send_read_byte(sendbuf[i]);
	}
}


/**	--------------------------------------
*	函数功能：	SPI接收多个字节
*	参	数：	readbuf：接收数据缓冲区，datalen：要接收的字节长度
*	返回值：		无
*	----------------------------------------
*/
void spi_read(uint8_t *readbuf,uint16_t datalen)
{
	uint16_t i;
	for(i=0;i<datalen;i++)
	{
		readbuf[i] = spi_send_read_byte(0xff);
	}
}


