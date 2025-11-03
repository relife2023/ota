#ifndef __MAIN_H
#define __MAIN_H

#include "Device/Include/stm32f10x.h"   // Device header



#define STM32_FLASH_START 		0x08000000	//扇区起始位置
#define STM32_PAGE_SIZE 			1024				//每个扇区大小
#define STM32_PAGE_NUM				64					//扇区个数


#define STM32_B_PAGE_NUM 			20					//B扇区个数

#define STM32_A_PAGE_NUM			(STM32_PAGE_NUM - STM32_B_PAGE_NUM)		//A扇区个数

#define STM32_A_PAGE_START		STM32_B_PAGE_NUM			//A区起始扇区
#define STM32_A_ADDR_START		(STM32_FLASH_START + STM32_A_PAGE_START * 1024)	//A区起始地址
	
#define OTA_SET_FLAG 						0xaabb1122

	
#define UPDATE_A_FLAG								0x00000001
#define	IAP_XMODEM_WAIT_FLAG 				0x00000002
#define	IAP_XMODEM_SEND_FLAG				0x00000004
#define SET_VERSION_FLAG						0x00000008
#define CMD_5_FLAG									0x00000010
#define XMODEM_SEND_FLASH_FLAG			0x00000020
#define CMD_6_FLAG									0x00000040
#define PRINF_INFO_FLAG							0x00000080
#define SET_4G_INFO_FLAG						0x00000100
#define TALK_4G_FLAG								0x00000200


typedef struct{
		uint32_t ota_flag;				//OTA更新标志位
		uint32_t file_len[11]; 		//w25q64每一块的数据长度
		uint8_t ota_ver[32];			//版本号
}ota_infocb;


typedef struct{
		uint8_t Xmodem_data_buf[STM32_PAGE_SIZE];		//数据缓冲区
		uint32_t w25q64_block_num;									//w25q64，第几块
		uint32_t Xmodem_timeout;										//超时时间
		uint32_t Xmodem_package_num;								//接收数据包的数量
		uint32_t Xmodem_crc;												//校验（Xmodem）
}ota_update_data;


#define OTA_INFOCB_SIZE		sizeof(ota_infocb)

extern ota_infocb ota_info;
extern ota_update_data update_data;
extern uint32_t boot_flag;

#endif

