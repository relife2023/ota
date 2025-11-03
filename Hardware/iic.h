#ifndef __IIC_H
#define __IIC_H

#include "Device/Include/stm32f10x.h"   // Device header
#include "Delay.h"
#include "usart.h"


#define		IIC_GPIO_PORT			GPIOB		
#define 	SCL_Pin 					GPIO_Pin_1
#define 	SDA_Pin 					GPIO_Pin_0
#define		IIC_GPIO_CLK			RCC_APB2Periph_GPIOB

#define 	SCL_H					GPIO_SetBits(IIC_GPIO_PORT,SCL_Pin)
#define 	SCL_L					GPIO_ResetBits(IIC_GPIO_PORT,SCL_Pin)

#define 	SDA_H				GPIO_SetBits(IIC_GPIO_PORT,SDA_Pin)
#define 	SDA_L				GPIO_ResetBits(IIC_GPIO_PORT,SDA_Pin)

#define 	READ_SDA		GPIO_ReadInputDataBit(IIC_GPIO_PORT,SDA_Pin)


void iic_init(void);

void iic_start(void);

void iic_stop(void);

void iic_send_byte(uint8_t bit);

uint8_t iic_recv_byte(uint8_t ack);
uint8_t iic_wait_ack(void);

#endif
