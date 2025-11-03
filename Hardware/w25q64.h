#ifndef __W25Q64_H
#define __W25Q64_H

#include "Device/Include/stm32f10x.h"   // Device header
#include "spi.h"
#include "usart.h"


#define SPI_GPIO_PORT		GPIOA
#define SPI_GPIO_CLK		RCC_APB2Periph_GPIOA
#define SPI_CS					GPIO_Pin_4
#define CS_DISABLE			GPIO_SetBits(SPI_GPIO_PORT,SPI_CS)	
#define CS_ENABLE				GPIO_ResetBits(SPI_GPIO_PORT,SPI_CS)




void w25q64_init(void);
void w25q64_wait_busy(void);
void w25q64_write_enable(void);
void w25q64_erase64k(uint8_t block);
void w25q64_write_page(uint8_t *buf,uint16_t pageNum);
void w25q64_read(uint8_t *buf,uint32_t addr,uint32_t data_len);

void w25q64_test(void);
#endif
