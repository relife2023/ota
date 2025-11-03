#ifndef __BOOT_H
#define __BOOT_H

#include "Device/Include/stm32f10x.h"   // Device header
#include "main.h"
#include "Delay.h"
#include "OLED.h"
#include "usart.h"
#include "at24c02.h"
#include "iic.h"
#include "w25q64.h"
#include "flash.h"
#include "string.h"
#include "stdio.h"
#include "4g.h"



typedef void (*load_a)(void);

void BootLoader_Branch(void);

void LOAD_A(uint32_t addr);
__asm void MSR_SP(uint32_t addr);

void BootLoader_Clear(void);

uint8_t BootLoader_Enter(uint16_t timeout);

void BootLoader_info(void);


void BootLoader_Event(uint8_t *data,uint16_t data_len);

uint16_t Xmodem_CRC16(uint8_t *data,uint16_t datalen);

	
extern uint16_t filling_len ;			//Ìî³ä×Ö½Ú³¤¶È


#endif
