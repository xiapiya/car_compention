#include "pid_app.h" 

/* PID 控制器实例 */
PID_T pid_speed_left;   // 速度环


PidParams_t pid_params_left = {
    .kp = 5.0f,        
    .ki = 0.0f,       
    .kd = 0.0f,         
    .out_min = -100.0f,
    .out_max = 100.0f,
};


bool pid_running = false; // PID 控制使能开关

/**
 * @brief PID初始化
 */
void PID_Init(void)
{
    // 初始化左轮速度PID
    pid_init(&pid_speed_left,
             pid_params_left.kp, 
             pid_params_left.ki, 
             pid_params_left.kd,
             0.0f, 
             pid_params_left.out_max);

    
    // 设置初始目标速度为0
    pid_set_target(&pid_speed_left, 0);
}



/**
 * @brief PID控制任务(需要定时调用,如10ms)
 */
void PID_Task(void)
{

//    int output_left = 0;
//    
//    // 检查PID是否使能
//    if(pid_running == false) 
//    {
//        // 未使能时停止电机
//        Motor_SetSpeed(&motor_one, 0);
//        return;
//    }
//    
//    // 使用增量式PID计算速度环输出
//    output_left = pid_calculate_incremental(&pid_speed_left, motor_ones.speed_cm_s);

//    
//    // 输出限幅(限制在电机速度范围内)
//    output_left = pid_constrain(output_left, pid_params_left.out_min, pid_params_left.out_max);

//    
//    // 设置电机速度
//    Motor_SetSpeed(&motor_one, (int8_t)output_left);
		

		my_USART1_Printf("{Target_Speed}%.1f,%.1f\r\n",
                 pid_speed_left.target,      // 目标（固定参考线）
                 motor_ones.speed_cm_s);               // 返回值）		

}
//, PID_Output: %d\r\n
