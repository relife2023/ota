#ifndef __AT24C02_H
#define __AT24C02_H

#include "Device/Include/stm32f10x.h"   // Device header
#include "iic.h"
#include "Delay.h"
#include "usart.h"
#include "string.h"
#include "main.h"


#define AT24_W 0xA0
#define AT24_R 0xA1

//总共256字节，16页，1页16字节

uint8_t at24c02_write_byte(uint8_t addr,uint8_t data);
uint8_t at24c02_write_page(uint8_t addr,uint8_t *data);
uint8_t at24_read_data(uint8_t addr,uint8_t *data,uint16_t len);

void iic_test(void);

void at24c02_read_ota_info(void);

void at24c02_write_ota_info(void);


void at24c02_test(void);

#endif
