#ifndef __USART_H
#define __USART_H

#include "Device/Include/stm32f10x.h"   // Device header
#include "stdarg.h"
#include "stdio.h"
#include "string.h"


//缓冲区总大小
#define BUF_SIZE 2048

//单个数据帧的最大容量
#define RX_MAX_SIZE  256	

//数据包的数量（最大未处理数据帧数量）
#define NUM 10

//定义数据包的开始位置和结束位置，用于不定长数据
typedef struct{
	uint8_t *start;
	uint8_t *end;
}buf_p;

//数据包结构体
typedef struct{
	
	uint16_t 	rx_count;			//当前数据的总数量
	buf_p 		rx_data[NUM];	//最大数据包的容量下的总数量
	buf_p*		rx_buf_in;		//数据包的存放位置
	buf_p*		rx_buf_out;		//数据包的输出位置
	buf_p*		rx_buf_end;		//数据包的结束位置
}buf_cb;


void u1_init(uint32_t baudrate);
void dma_init(uint32_t base);
void u1_cb_init(void);
void usart_printf(char *format,...);
void usart_test(void);



//总缓冲区
extern uint8_t rx_buf[BUF_SIZE];
extern uint8_t tx_buf[BUF_SIZE];
//数据包结构体
extern buf_cb	u1_cb;



//4g
//总缓冲区
extern uint8_t u2_rx_buf[BUF_SIZE];
extern uint8_t u2_tx_buf[BUF_SIZE];
//数据包结构体
extern buf_cb	u2_cb;



void u2_init(uint32_t baudrate);
void u2_cb_init(void);
void dma_cat1_init(uint32_t base);
void usart2_printf(char *format,...);

#endif

