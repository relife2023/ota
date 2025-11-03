#ifndef __FLASH_H
#define __FLASH_H

#include "Device/Include/stm32f10x.h"   // Device header
#include "Delay.h"


void flash_erase(uint16_t start,uint16_t num);

void flash_write(uint32_t addr,uint32_t *data,uint32_t num);


uint32_t get_flash_size_from_register(void);

void flash_test(void);

#endif

