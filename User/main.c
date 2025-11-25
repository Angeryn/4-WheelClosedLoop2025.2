#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "Serial.h"
#include "JY62.h"
#include "ax_motor.h" 
#include "Encoder.h"
#include "Timer1.h"
#include "PID.h"
#include "Key.h"
#include "PidMode.h"
#include "Math.h"

//float Pitch,Roll,Yaw,Yaw1;

//PID模式选择变量，默认全部置0，即PID停止状态，想让哪个工作就让哪个置1
uint8_t Mode[3]={0,0,0};

int main(void)
{
	OLED_Init();
	Key_Init();
	
	// NVIC中断优先级分组，放在main函数里配置防止重复配置
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	//初始化USART
	Serial_Init();        
	
	// 初始化编码器和定时器
    Encoder_Init();
    Timer1_Init();
	AX_MOTOR_Init();

	
	OLED_ShowString(1, 1, "ValA:");
	OLED_ShowString(2, 1, "CntA:");
	OLED_ShowString(3, 1, "CnA0:");



//	PID_PositionMode(Mode,0,1980,1980,1980);
	PID_SpeedMode(Mode,0,20,20,20);
//	PID_CascadePosition(Mode,0,1980,1980,1980);


	Delay_ms(10000);
	PID_Stop(Mode);
	while (1)
	{
//		//模式1：单位置控制
//		PID_PositionMode(Mode,990,990,990,990);
		//模式2：单速度控制
//		PID_SpeedMode(Mode,0,20,20,20);
//		Delay_ms(5000);
//		PID_SpeedStop(Mode);
		
//		OLED_ShowSignedNum(1, 7, Encoder_A_Val(), 6);//经测试C轮可以正常计数
//		OLED_ShowSignedNum(2, 7, Encoder_Count_A, 6);//经测试C轮可以正常计数
//		OLED_ShowSignedNum(3, 7, Encoder_Count_A0, 6);//经测试C轮可以正常计数



		/*打印位置至串口*/
//		Serial_Printf("%d,%d,%d,%d\r\n",Encoder_A_Location(),Encoder_B_Location(),Encoder_C_Location(),Encoder_D_Location());
		/*打印速度至串口*/
		//Serial_Printf("%.2f\r\n",LocationPID_B.Out);
//		Serial_Printf("%d\r\n",Mode[2]);
	}
}


// TIM1 更新中断处理函数
void TIM1_UP_IRQHandler(void)//根据前面的定时器配置可知，定时器刷新时间为40ms，即0.04s记一次数据
{
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
        __disable_irq();
		
		
		//PID位置调控
		if(Mode[0]==1)
		{
			Motor_PIDLocation();
		}
		
		//PID速度调控——测试
		if(Mode[1]==1)
		{
			Motor_PIDSpeed();
		}
		//PID串级位置速度
		if(Mode[2]==1)
		{
			Cascade_PIDPosition(10);//注意里面是速度
		}
		
			
        __enable_irq();

        // 清除 TIM1 更新中断标志
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}

