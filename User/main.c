#include "stm32f10x.h"   // Device header
#include "main.h"
#include "Delay.h"
#include "OLED.h"
#include "usart.h"
#include "at24c02.h"
#include "iic.h"
#include "w25q64.h"
#include "flash.h"
#include "boot.h"
#include "flash.h"
#include "4g.h"


ota_infocb ota_info;
ota_update_data update_data;

uint32_t boot_flag;


int main(void)
{
	OLED_Init();
	u1_init(9600);
	u2_init(115200);
	uint16_t i;
	iic_init();		//at24c02初始化
	w25q64_init();			
	
	at24c02_read_ota_info();			//读取保存的数据
	
	//跳转A区或者进入命令行
	BootLoader_Branch();
	
	//1.设置sp，a区起始地址，跳转到a区
	//2.设置pc，a区起始地址+4，执行a区代码
	//相当于复位按键，用到的寄存器全部reset

	//r13	sp寄存器		r14返回寄存器 	r15  pc寄存器（下一行代码的运行位置）
	
	cat1_init();
	
	
	while (1)
	{	
		
		Delay_ms(10);
		
		
		//如果有数据的时候
		if(u1_cb.rx_buf_out != u1_cb.rx_buf_in )			
		{
			if(boot_flag & TALK_4G_FLAG)
			{
				cat1_event( u1_cb.rx_buf_out->start,u1_cb.rx_buf_out->end - u1_cb.rx_buf_out->start +1);
			}
			else
			{
				//事件处理
				BootLoader_Event( u1_cb.rx_buf_out->start,u1_cb.rx_buf_out->end - u1_cb.rx_buf_out->start +1);
			}
			u1_cb.rx_buf_out++;
			//缓冲区满
			if(u1_cb.rx_buf_out == u1_cb.rx_buf_end)
			{	
				u1_cb.rx_buf_out = &u1_cb.rx_data[0];
			}
		}
		
		
		

		
		//如果有数据的时候
		if(u2_cb.rx_buf_out != u2_cb.rx_buf_in )			
		{
			
			usart_printf("本次接收%d个数据\r\n",u2_cb.rx_buf_out->end - u2_cb.rx_buf_out->start +1);
			
//			for(uint16_t i=0;i<u2_cb.rx_buf_out->end - u2_cb.rx_buf_out->start +1 ;i++)
//			{
//				usart_printf("接收的数据为:%02x\r\n",u2_cb.rx_buf_out->start[i]);
//			}
			
			 for(uint16_t i = 0; i < u2_cb.rx_buf_out->end - u2_cb.rx_buf_out->start +1; i++) {
            uint8_t byte = u2_cb.rx_buf_out->start[i];
            if(byte == '\r') {
                usart_printf("\\r");
            } else if(byte == '\n') {
                usart_printf("\\n");
            } else if(byte >= 32 && byte <= 126) {
                usart_printf("%c", byte);
            } else {
                usart_printf("[%02X]", byte);
            }
        }
			
			//事件处理
			//u2_Event(u2_cb.rx_buf_out->start,u2_cb.rx_buf_out->end - u2_cb.rx_buf_out->start +1);
			u2_cb.rx_buf_out++;
			//缓冲区满
			if(u2_cb.rx_buf_out == u2_cb.rx_buf_end)
			{	
				u2_cb.rx_buf_out = &u2_cb.rx_data[0];
			}
		}
		
		
		
		//等待消息发送
		if(boot_flag & IAP_XMODEM_WAIT_FLAG)
		{
			//定时发送
			if(update_data.Xmodem_timeout >= 100)
			{
				usart_printf("C");
				update_data.Xmodem_timeout = 0;
			}
			update_data.Xmodem_timeout ++;

		}
			
			
		
		
		//OTA升级标志位
		if(boot_flag & UPDATE_A_FLAG)
		{
			//在w25q64对应块中的文件总长度
			usart_printf("长度为%d \r\n",ota_info.file_len[update_data.w25q64_block_num]);
		
			
			//只能是4的整数倍文件
			if(ota_info.file_len[update_data.w25q64_block_num] % 4 ==0)
			{
				
					//擦除内部flash
					flash_erase(STM32_A_PAGE_START,STM32_A_PAGE_NUM);
					Delay_ms(4);
					
					usart_printf("擦除内部flash完毕\r\n");
					
					usart_printf("正在写入...\r\n");
						
					//读取第几个程序的多少长度，装入缓冲区中
					//ota_info.file_len[update_data.w25q64_block_num]/STM32_PAGE_SIZE 表示要读取程序的次数
					for(i=0;i<ota_info.file_len[update_data.w25q64_block_num] / STM32_PAGE_SIZE;i++)
					{
						
						//从w25q64中读取数据
						w25q64_read(update_data.Xmodem_data_buf,
						i * 1024 + update_data.w25q64_block_num * 64 * 1024, //块地址 加 页内地址
						STM32_PAGE_SIZE);
									
						Delay_ms(1);
						
						//写入到内部flash中
						flash_write(STM32_A_ADDR_START + i * STM32_PAGE_SIZE,	//A区地址 + 偏移地址
							(uint32_t *)update_data.Xmodem_data_buf,
						STM32_PAGE_SIZE);
						
						Delay_ms(1);
						usart_printf("已经写入%d字节\r\n",(STM32_PAGE_SIZE * i) );
						
					}
					//如果有剩余的字节
					if(ota_info.file_len[update_data.w25q64_block_num] % 1024 !=0)
					{
						//读取剩余字节数
						w25q64_read(update_data.Xmodem_data_buf,
						i*1024 + update_data.w25q64_block_num*64*1024,
						ota_info.file_len[update_data.w25q64_block_num] % 1024);	
						
						Delay_ms(1);
						
						usart_printf("%d剩余的字节数量\r\n",ota_info.file_len[update_data.w25q64_block_num] % 1024);
						usart_printf("填充的字节数量为：%d\r\n",filling_len);
						
						//写入剩余字节数
						flash_write(STM32_A_ADDR_START + i*STM32_PAGE_SIZE,	//A区地址 + 偏移地址
							(uint32_t *)update_data.Xmodem_data_buf,
							ota_info.file_len[update_data.w25q64_block_num] % 1024  );
						
						Delay_ms(1);
					}
					
					//如果都不是
					if(update_data.w25q64_block_num == 0)
					{
						ota_info.ota_flag = 0;
						at24c02_write_ota_info();
						
					}
					usart_printf("A区更新完毕 \r\n");
					Delay_ms(5);
					NVIC_SystemReset();
				}
			else
			{
				usart_printf("长度错误 \r\n");
				boot_flag &= ~UPDATE_A_FLAG;
			}
		}
	}
}
