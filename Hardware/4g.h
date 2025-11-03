#ifndef __MY4G_H
#define __MY4G_H


#include "main.h"
#include "delay.h"
#include "usart.h"
#include "boot.h"

//#define LINK_A_PIN					GPIO_Pin_13
//#define RESET_PIN						GPIO_Pin_14
//#define GM_4G_GPIO_PORT			GPIOB
//#define GM_4G_GPIO_CLK			RCC_APB2Periph_GPIOB

#define 	CLIENT_ID					
#define		USER_NAME	
#define 	PASSWORD


void cat1_init(void);		//¸´Î»4gÄ£¿é

void cat1_info(void);

void cat1_Event(uint8_t *data,uint16_t data_len);
void cat1_event(uint8_t *data,uint16_t data_len);

#endif
