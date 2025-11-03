#include "flash.h"

/**	--------------------------------------
*	函数功能：	内部flash，擦除数据
*	参	数：	start：擦除起始地址，num：擦除页的数量
*	返回值：		无
*	----------------------------------------
*/
void flash_erase(uint16_t start,uint16_t num)
{
	FLASH_Unlock();
	
	for(uint8_t i =0;i<num ; i++)
	{
		
		FLASH_ErasePage( (0x08000000 + start*1024+1024 * i) );
		Delay_ms(10);
	}

	FLASH_Lock();
}


/**	--------------------------------------
*	函数功能：	内部flash，写多个字节
*	参	数：	addr：起始地址，data：数据缓冲区，num：总字节数量
*	返回值：		无
*	----------------------------------------
*/
void flash_write(uint32_t addr,uint32_t *data,uint32_t num)
{
	FLASH_Unlock();
	
	while(num)
	{
		FLASH_ProgramWord(addr,*data);
		num -=4;
		addr +=4;
		data ++;
		Delay_ms(10);
	}
	
	FLASH_Lock();
	
}

/**	--------------------------------------
*	函数功能：	内部flash，获取闪存大小
*	参	数：	无
*	返回值：		闪存大小（KB）
*	----------------------------------------
*/
uint32_t get_flash_size_from_register(void)
{
    return (*((uint16_t*)0x1FFFF7E0));	// 返回单位是KB
}



/**	--------------------------------------
*	函数功能：	内部flash，测试程序
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void flash_test(void)
{
		uint32_t buf[1024];
		uint32_t i;
		
		flash_erase(60,4);
	
		for(i =0;i<1024;i++)
			buf[i] = 0x12312311;
	
	
		flash_write(60*1024+ 0x08000000,buf,1024*4);
		
		//uint32_t vla = *(uint32_t *)((0x08000000+1024*60));
		
}



