#include "boot.h"


load_a load_A;

uint16_t filling_len = 0;

/**	--------------------------------------
*	函数功能：	BootLoader分支选择
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void BootLoader_Branch(void)
{
		if(BootLoader_Enter(200) == 0)
		{
				//如果设置了OTA更新标志位
				if(ota_info.ota_flag == OTA_SET_FLAG)
				{
					usart_printf("ota更新\r\n");
					
					boot_flag |= UPDATE_A_FLAG;
					update_data.w25q64_block_num = 0;			//重置w25q64块号
					
				}
				else
				{
					//usart_printf("正在跳转A分区\r\n");
					//LOAD_A(STM32_A_ADDR_START);
				}
		}
		usart_printf("进入命令行\r\n");
		BootLoader_info();
		
}


/**	--------------------------------------
*	函数功能：	BootLoader菜单选择
*	参	数：	timeout，超时的时间
*	返回值：		1：进入菜单选择，0：超时，不进入
*	----------------------------------------
*/
uint8_t  BootLoader_Enter(uint16_t timeout)
{
	usart_printf("%ds时间内，输入小写字母'w'进入BootLoader命令行\r\n",timeout/50);
	
	while(timeout -- )
	{
		Delay_ms(20);
		if(rx_buf[0] == 'w')
		{
			return 1;
		}
	}
	
	return 0;
}



/**	--------------------------------------
*	函数功能：	BootLoader命令行
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void BootLoader_info(void)
{
	usart_printf("\r\n");
	usart_printf("[0]重启\r\n");
	usart_printf("[1]擦除A区\r\n");
	usart_printf("[2]串口iap下载程序\r\n");
	usart_printf("[3]设置OTA版本号\r\n");
	usart_printf("[4]查询OTA版本号\r\n");
	usart_printf("[5]向外部flash发送程序\r\n");
	usart_printf("[6]选中外部flash程序\r\n");
	usart_printf("[7]查看外部flash程序\r\n");
	usart_printf("[8]清除外部flash程序\r\n");
	usart_printf("[9]进入4G通信\r\n");
}


/**	--------------------------------------
*	函数功能：	BootLoader事件选择
*	参	数：	data：匹配事件的数据，data_len：数据长度
*	返回值：		无
*	----------------------------------------
*/
void BootLoader_Event(uint8_t *data,uint16_t data_len)
{
	int temp;
	
	//如果没有事件标志位
	if(boot_flag == 0)
	{
		if((data_len == 1)&&(data[0]=='1'))
		{
			usart_printf("擦除A区中\r\n");
			flash_erase(STM32_A_PAGE_START,STM32_A_PAGE_NUM);		//擦除整个A区
			usart_printf("擦除A区完毕\r\n");
		}
		else if((data_len == 1)&&(data[0]=='2'))
		{
			usart_printf("擦除A区中\r\n");
			flash_erase(STM32_A_PAGE_START,STM32_A_PAGE_NUM);			//擦除整个A区
			usart_printf("擦除A区完毕\r\n");
			
			usart_printf("通过Xmodem协议，串口iap程序下载，请传输bin格式文件\r\n");
			boot_flag |= (IAP_XMODEM_WAIT_FLAG |	IAP_XMODEM_SEND_FLAG);		//设置标志位，等待信息发送，信息正式接收
			update_data.Xmodem_timeout = 0;			//重置超时时间
			update_data.Xmodem_package_num = 0;				//重置包的数量
		}
		else if((data_len == 1)&&(data[0]=='3'))
		{
			usart_printf("设置OTA版本号\r\n");
			boot_flag |= SET_VERSION_FLAG;					//设置版本标志位
			
		}
		else if((data_len == 1)&&(data[0]=='4'))
		{
			usart_printf("查询OTA版本号\r\n");
			at24c02_read_ota_info();
			usart_printf("OTA版本号：%s\r\n",ota_info.ota_ver);
			BootLoader_info();
			
		}
		else if((data_len == 1)&&(data[0]=='5'))
		{
			usart_printf("向外部flash发送程序，输入需要使用的块编号（1-9）\r\n");
			boot_flag |= CMD_5_FLAG;			
			
		}
		else if((data_len == 1)&&(data[0]=='6'))
		{
			usart_printf("使用外部flash程序，输入需要使用的块编号（1-9）\r\n");
			boot_flag |= CMD_6_FLAG;			
			
		}
		else if((data_len == 1)&&(data[0]=='7'))
		{
			at24c02_read_ota_info();
			
			for(uint8_t i = 1;i<10 ; i++)
			{
				usart_printf("块号：%d,容量为:%d\r\n",i,ota_info.file_len[i]);
				usart_printf("\r\n");
			}
			
		}
		else if((data_len == 1)&&(data[0]=='8'))
		{
			usart_printf("擦除外部flash程序\r\n");
			for(uint8_t k = 1;k<10;k++)
			{
				ota_info.file_len[k] = 0;
				w25q64_erase64k(k);
				Delay_ms(1);
			}
			usart_printf("擦除外部flash程序完毕\r\n");
			at24c02_write_ota_info();
			BootLoader_info();
			
		}
		else if((data_len == 1)&&(data[0]=='9'))
		{
			//usart_printf("请设置服务器连接信息\r\n");
			boot_flag |= SET_4G_INFO_FLAG;
			cat1_info();
			
		}
		else if((data_len == 1)&&(data[0]=='0'))
		{
			usart_printf("重启\r\n");
			Delay_ms(20);
			NVIC_SystemReset();						
		}
	}
	

/**	--------------------------------------
*	函数功能：	串口iap下载，外部flash下载
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
	else if(boot_flag & IAP_XMODEM_SEND_FLAG)
	{
		//当发送的是数据时
		if(( data_len == 133 )&&(data[0]== 0x01))			//判断包头，与数据长度是否一致
		{
			boot_flag &= ~(IAP_XMODEM_WAIT_FLAG );						//清除等待信息发送标志位
			
			update_data.Xmodem_crc = Xmodem_CRC16(&data[3],128);			//通过数据包，生成校验码
			
			if(update_data .Xmodem_crc == data[131]*256 + data[132])			//(16位)校验码一致，继续发送
			{
				update_data.Xmodem_package_num ++ ;		//数据包加1
				
				//将数据包（128字节）的内容，拷贝到结构体中
				//(STM32_PAGE_SIZE /128)) 	表示一个扇区能装下多少数据包
				//((update_data.Xmodem_package_num - 1 ) % (STM32_PAGE_SIZE /128)) 	表示第几个数据包（0——7）
				memcpy(&update_data.Xmodem_data_buf[((update_data.Xmodem_package_num - 1 ) % (STM32_PAGE_SIZE /128)) * 128] , &data[3], 128);
				
				usart_printf("\x06");			//接收成功，继续接收(ack)
				
				Delay_ms(1);
				if( update_data.Xmodem_package_num %((STM32_PAGE_SIZE/128)) == 0 )			//数据包（8个）凑满了一页
				{
					//如果是向外部flash发送程序
					if(boot_flag & XMODEM_SEND_FLASH_FLAG)
					{
						//w25q64一次写一页，一页写256字节
						for(uint8_t i =0 ;i < 4;i++)
						{
							//结构体的数据缓冲区中，每次偏移256个字节
							//一共是256块，所以块地址是		update_data.w25q64_block_num * 16 * 16
							//页地址是			(update_data.Xmodem_package_num/8 - 1 ) * 4 + i
							w25q64_write_page(&update_data.Xmodem_data_buf[i*256], 
							((update_data.Xmodem_package_num/8 - 1) * 4)+ i + update_data.w25q64_block_num * 16 * 16);
							
							Delay_ms(1);
						}
						
					}
					else				//串口iap下载
					{
						//结构体内容，写入内部flash
						//((update_data.Xmodem_package_num/(STM32_PAGE_SIZE /128))-1)	表示第几个扇区
						flash_write(STM32_A_ADDR_START	+	((update_data.Xmodem_package_num/(STM32_PAGE_SIZE /128))-1)*STM32_PAGE_SIZE,
							(uint32_t *)update_data.Xmodem_data_buf,
							STM32_PAGE_SIZE);
						
						Delay_ms(1);
					}
					
				
				}
			}
			else			//校验位不一致
			{
				usart_printf("\x15");		//校验位不一致，重新发送该包
			}
		}
		
		//此时发送的是，结束符EOT
		if((data_len == 1 )&&(data[0]== 0x04))		//如果发送结束了
		{
			usart_printf("\x06");		//接收成功
			
			//如果数据包的剩余数量不足以凑满一页
			if(update_data.Xmodem_package_num %((STM32_PAGE_SIZE /128)) != 0)			
			{
				
				
				//将填充字节删除掉
				for(int k = update_data.Xmodem_package_num %((STM32_PAGE_SIZE /128))*128 -1 ; k>=0 ; k--)
				{
					if(update_data.Xmodem_data_buf[k] != 0x1A)
					{
						break;
					}
					else if(update_data.Xmodem_data_buf[k] == 0x1A)
					{
						update_data.Xmodem_data_buf[k] = 0xff;			//第一种方法，写入外部flash时，删除填充字节
						filling_len ++ ;														//第二种方法，在写入内部flash时，删除填充字节的长度
					}
				}
				
				
					if(boot_flag & XMODEM_SEND_FLASH_FLAG)
					{
						//因为w25q64一次写一页，一页256字节
						for(uint8_t i =0 ;i<4;i++)
						{
							//结构体的数据缓冲区中，每次偏移256个字节
							//
							w25q64_write_page(&update_data.Xmodem_data_buf[i*256], 
							(update_data.Xmodem_package_num / 8) * 4 + i + update_data.w25q64_block_num * 16 * 16);
							
							Delay_ms(1);
						}
					}
					else
					{
						//直接将结构体中的数据，写入到内部flash中
						flash_write(STM32_A_ADDR_START+	( (update_data.Xmodem_package_num/(STM32_PAGE_SIZE /128)))*STM32_PAGE_SIZE,
							(uint32_t *)update_data.Xmodem_data_buf,
							(update_data.Xmodem_package_num%(STM32_PAGE_SIZE /128)*128));
						
						Delay_ms(1);
					}
			}
			boot_flag &= ~IAP_XMODEM_SEND_FLAG;		//清除接收数据标志位
			
			if(boot_flag & XMODEM_SEND_FLASH_FLAG)	//如果是向外部flash发送程序
			{
				boot_flag &= ~( XMODEM_SEND_FLASH_FLAG);		//清除标志位
				ota_info.file_len[update_data.w25q64_block_num] =	update_data.Xmodem_package_num *128 ;		//记录这个块程序总数据量
				at24c02_write_ota_info();		//保存并写入
				Delay_ms(1);
				BootLoader_info();
			}
			else			//如果是串口iap
			{
				Delay_ms(1);
				NVIC_SystemReset();			//重启
			}
		}
	}

	
	
/**	--------------------------------------
*	函数功能：	版本号标志位，用于设置版本号
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
	else if(boot_flag & SET_VERSION_FLAG)
	{
		if(	data_len == 26 )
		{
			//VER-1.1.1-2024/02/13-12:00
			if(sscanf((char *)data,"VER-%d.%d.%d-%d/%d/%d-%d:%d",&temp,&temp,&temp,&temp,&temp,&temp,&temp,&temp)==8)
			{
				memset(ota_info.ota_ver,0,sizeof(ota_info.ota_ver));		//清理结构体内容
				memcpy(ota_info.ota_ver,data,26);			//版本信息拷贝到结构体中
				at24c02_write_ota_info();							//结构体写入到24c02中
				usart_printf("版本号设置成功\r\n");
				
				boot_flag &= ~SET_VERSION_FLAG;				//清除设置版本号标志位
			}
			else
			{
				usart_printf("版本号格式错误\r\n");
			}
		}
		else
		{
			usart_printf("版本号长度错误\r\n");
		}
	}
	
	
/**	--------------------------------------
*	函数功能：	向外部flash发送bin文件标志位
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
	else if(boot_flag & CMD_5_FLAG)
	{
		if(data_len == 1)			//数据长度判断
		{
			if(data[0]>=0x31 && data[0]<=0x39)			//数据范围判断
			{
				update_data.w25q64_block_num = data[0] - 0x30;		//提取相应的数字
				boot_flag |= (IAP_XMODEM_WAIT_FLAG |	IAP_XMODEM_SEND_FLAG | XMODEM_SEND_FLASH_FLAG);
				
				update_data.Xmodem_timeout = 0;						//重置超时时间
				update_data.Xmodem_package_num = 0;				//重置当前包的数量
				
				ota_info.file_len[update_data.w25q64_block_num] = 0;		//重置对应的块程序长度
				
				w25q64_erase64k(update_data.w25q64_block_num);					//写入之前先擦除
				Delay_ms(5);
				
				boot_flag &= ~( CMD_5_FLAG);		//清除标志位
				usart_printf("通过Xmodem协议，向外部flash第%d块下载程序，请传输bin格式文件\r\n",update_data.w25q64_block_num);
			}
			else
			{
				usart_printf("编号错误\r\n");
			}
		}
		else
		{
			usart_printf("数据长度错误\r\n");
		}
	}
		
/**	--------------------------------------
*	函数功能：	从外部flash下载bin文件标志位
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
	else if(boot_flag & CMD_6_FLAG)
	{
		if(data_len == 1)			//数据长度判断
		{
			if(data[0]>=0x31 && data[0]<=0x39)			//数据范围判断
			{
				update_data.w25q64_block_num = data[0] - 0x30;		//提取相应的数字
				boot_flag |= UPDATE_A_FLAG;					//ota更新标志位
				boot_flag &= ~CMD_6_FLAG;				
			}
			else
			{
				usart_printf("编号错误\r\n");
			}
		}
		else
		{
			usart_printf("数据长度错误\r\n");
		}
	}
	

	
/**	--------------------------------------
*	函数功能：	设置服务器信息
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
	else if(boot_flag & SET_4G_INFO_FLAG)
	{
		boot_flag &= ~SET_4G_INFO_FLAG;
		boot_flag |= TALK_4G_FLAG;
	}
	
/**	--------------------------------------
*	函数功能：	设置服务器信息
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/

	

}


/**	--------------------------------------
*	函数功能：	sp堆栈指针赋值
*	参	数：	addr：赋值地址
*	返回值：		无
*	----------------------------------------
*/
__asm void MSR_SP(uint32_t addr)
{
	//函数参数，会赋值给r0 - r3寄存器 
	MSR MSP,r0			//msr 将通用寄存器放在系统寄存器上
	BX r14  				//分支交换语句，跳转到r14寄存器
}



/**	--------------------------------------
*	函数功能：	跳转A分区，如果A区有程序则跳转
*	参	数：	addr，A区的地址
*	返回值：		无
*	----------------------------------------
*/
void LOAD_A(uint32_t addr)
{

	//查看flash空间存储的内容是否为堆栈指针范围（说明A区有程序），如果不在范围内，说明没有程序（0xffffffff）
	if((*(uint32_t *)addr >= 0x20000000) && (*(uint32_t *)addr <= 0x20004FFF) )
	{
		//
		usart_printf("flash空间有程序\r\n");
		
		//重定向中断表
		MSR_SP(*(uint32_t *)addr);
		
		usart_printf("重定向成功\r\n");
		//设置pc指针
		load_A = (load_a)*(uint32_t *)(addr +4);
		
		usart_printf("PC指针设置成功\r\n");
		
		//复位一些寄存器
		BootLoader_Clear();			//BUG 外部flash下载程序后，复位失败 ---- 串口iap下载成功
		
		//跳转A区
		load_A();
		
		usart_printf("但是跳转失败\r\n");
		
	}
	else
	{
		usart_printf("flash空间有误\r\n");
		usart_printf("跳转失败\r\n");
	}
}




/**	--------------------------------------
*	函数功能：	寄存器复位
*	参	数：	无
*	返回值：		无
*	----------------------------------------
*/
void BootLoader_Clear(void)
{
	USART_DeInit(USART1);
	GPIO_DeInit(GPIOA);
	GPIO_DeInit(GPIOB);
}


/**	--------------------------------------
*	函数功能：	Xmodem协议，crc校验位
*	参	数：	data：数据，datalen：数据长度
*	返回值：		返回校验位
*	----------------------------------------
*/
uint16_t Xmodem_CRC16(uint8_t *data,uint16_t datalen)
{
	uint8_t i;
	uint16_t CRC_init = 0x0000;
	uint16_t CRC_copy =	0x1021;
	
	while(datalen--)
	{
		CRC_init = (*data << 8) ^ CRC_init;
		
		for(i = 0;i<8;i++)
		{
			if(CRC_init & 0x8000)
				CRC_init = (CRC_init << 1) ^ CRC_copy;
			else
				CRC_init = (CRC_init << 1);
			
		}
		data ++;
	}

	return CRC_init;
}


