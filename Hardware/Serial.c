#include "stm32f10x.h"                  // Device header
#include <stdio.h>
#include <stdarg.h>

void Serial_Init(void)
{
    // ??USART1?USART3???
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE); // USART1?APB2???
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE); // USART3?APB1???

    // ??GPIOA?GPIOB???
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    // ??USART1?TX?? (PA9)
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // ??USART1?RX?? (PA10)
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // ??USART3?TX?? (PB10)
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10; // ???PB10
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // ??USART3?RX?? (PB11)
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // ??USART1
    USART_InitTypeDef USART_InitStructure;
    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_Init(USART1, &USART_InitStructure);

    // ??USART3
    USART_InitStructure.USART_BaudRate = 9600;
    USART_InitStructure.USART_Parity = USART_Parity_No; // ???
    USART_Init(USART3, &USART_InitStructure);

    // ??USART1?USART3?????
    USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);

    

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_Init(&NVIC_InitStructure);

    NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&NVIC_InitStructure);

    // ??USART1?USART3
    USART_Cmd(USART1, ENABLE);
    USART_Cmd(USART3, ENABLE);
}
void Serial_SendByte(uint8_t Byte)
{
	USART_SendData(USART3, Byte);
	while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET);
}

void Serial_SendArray(uint8_t *Array, uint16_t Length)
{
	uint16_t i;
	for (i = 0; i < Length; i ++)
	{
		Serial_SendByte(Array[i]);
	}
}

void Serial_SendString(char *String)
{
	uint8_t i;
	for (i = 0; String[i] != '\0'; i ++)
	{
		Serial_SendByte(String[i]);
	}
}

uint32_t Serial_Pow(uint32_t X, uint32_t Y)//求x的y次方
{
	uint32_t Result = 1;
	while (Y --)
	{
		Result *= X;
	}
	return Result;
}

void Serial_SendNumber(uint32_t Number, uint8_t Length)
{
	uint8_t i;
	for (i = 0; i < Length; i ++)
	{
		Serial_SendByte(Number / Serial_Pow(10, Length - i - 1) % 10 + '0');
	}
}
/*
*函数名：重定向函数
*功能：可将printf打印的位置从电脑屏幕转换至串口助手
*使用：Serial.h中写入STDIO.H，即可在主函数中直接使用printf()
**/
int fputc(int ch, FILE *f)
{
	Serial_SendByte(ch);
	return ch;
}

/*
 *函数名：串口封装printf函数（可变参数格式）
 **/
void Serial_Printf(char *format, ...)
{
	char String[100];
	va_list arg;//定义一个参数列表变量，前者为类型名，后者为变量名
	va_start(arg, format);//从format开始接收参数表，放在arg里面
	vsprintf(String, format, arg);//打印位置：String 格式化位置：format 参数表：arg
	va_end(arg);
	Serial_SendString(String);//把String发送出去
}

/*串口测试代码*/
//	Serial_SendByte(0x41);//发送一个字节数据，调用这个函数后就会产生一个0x41对应的波形
//	
//	uint8_t MyArray[] = {0x42, 0x43, 0x44, 0x45};
//	Serial_SendArray(MyArray, 4);//发送数组
//	
//	Serial_SendString("\r\nNum1=");//发送字符串
//	
//	Serial_SendNumber(111, 3);
//	
//	printf("\r\nNum2=%d", 222);
//	
//	/**
//	 *函数名：sprintf
//	 *功能：可以把格式化字符输出到一个字符串里，可以指定打印位置，不涉及重定向
//	 *使用：需要先定义一个字符串
//	 *参数：1打印输出的位置 2“引号内的内容” 3引号外的内容
//	 **/
//	char String[100];
//	sprintf(String, "\r\nNum3=%d", 333);
//	
//	Serial_SendString(String);//把字符串通过串口发送出去
//	
//	Serial_Printf("\r\nNum4=%d", 444);//封装好的printf函数，可直接调用
//	Serial_Printf("\r\n");
