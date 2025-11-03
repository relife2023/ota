#ifndef __SPI_H
#define __SPI_H

#include "Device/Include/stm32f10x.h"   // Device header


void my_spi_init(void);
uint8_t spi_send_read_byte(uint8_t data);
void spi_write(uint8_t *sendbuf,uint16_t datalen);
void spi_read(uint8_t *readbuf,uint16_t datalen);



#endif
