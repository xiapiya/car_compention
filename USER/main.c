#include "mydefine.h"

Motor_t motor_one;
Encoder motor_ones;
JY901B_t jy901b;
	
// GPIO初始化函数
void Motor_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    
    // 使能GPIOC时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    
    // 配置GPIO结构体
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_2;  // 配置Pin0和Pin2
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;            // 输出模式
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;           // 推挽输出
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;       // 高速
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;         // 无上下拉
    
    // 初始化GPIO
    GPIO_Init(GPIOC, &GPIO_InitStructure);
    
    // 设置初始状态为低电平（停止状态）
    GPIO_ResetBits(GPIOC, GPIO_Pin_0 | GPIO_Pin_2);
}


// 假设你有一个获取系统运行毫秒数的函数，例如来自 SysTick
// 如果没有，你需要实现一个，或者在初始化时传入 NULL (但这样时间戳功能不可用)
uint32_t my_get_sys_tick(void) {
    return system_tick; // 假设你的 usart.c 中定义的 system_tick 是全局可访问的毫秒计数
}

int main(void)
{ 

	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//设置系统中断优先级分组2
	delay_init(168);		//延时初始化 
	uart_init(115200);	//串口1初始化波特率为115200
	TIM3_Int_Init(1000-1,84-1);// 定时器3初始化
	scheduler_init();// 调度器初始化	
	
	uart2_init(9600);
//	JY901B_Create(&jy901b, my_get_sys_tick); 
//	JY901B_StartManualCalibration(&jy901b);
//	my_USART1_Printf("校准完成");

	TIM14_PWM_Init(1000-1, 5-1); // 初始化PWM频率为 16.8 kHz, 分辨率为1000级
	Motor_GPIO_Init();
	Motor_Create(&motor_one,TIM14,1,GPIOC,GPIO_Pin_0,GPIOC,GPIO_Pin_2,0);
	Motor_SetSpeed(&motor_one, 50);
	
	TIM4_Encoder_Init();
	Encoder_Driver_Init(&motor_ones, TIM4, 0);

	
	PID_Init();
	pid_running = true;  // 启动PID控制
  // 初始目标
	pid_set_target(&pid_speed_left, 25);



	I2C1_Init();
	//ping一下
	while(Ping())
	{
		delay_ms(1);
	}


	while(1)
	{
		scheduler_run();
	}
}

