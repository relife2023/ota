#ifndef __MQTT_H
#define __MQTT_H

#include "Device/Include/stm32f10x.h"   // Device header


typedef struct { 
	uint8_t pack_buf[512];
	uint16_t	message_id;		
	uint16_t	fix_len;		
	uint16_t 	variable_len;		//ø…±‰
	uint16_t	payload;				//∏∫‘ÿ
	uint16_t	remaining_len;	
	
}mqtt_cb;



#endif
