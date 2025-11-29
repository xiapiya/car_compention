#include "sensor_iic.h"

unsigned char Digtal;
unsigned char Anolog[8]={0};
unsigned char rx_buff[256]={0};
unsigned char Normal[8]={0};

void Sensor_Task(void)
{
	
	//获取传感器归一化结果
			IIC_Anolog_Normalize(0xff);//所有通道归一化都打开
			delay_ms(10);//设置完，需要等上一会。stm8的运算速度没stm32快，等一下，让传感器把数据刷新一下。
			if(IIC_Get_Anolog(Normal,8)){
			my_USART1_Printf("Normalize %d-%d-%d-%d-%d-%d-%d-%d\r\n",Normal[0],Normal[1],Normal[2],Normal[3],Normal[4],Normal[5],Normal[6],Normal[7]);

			}
	
}