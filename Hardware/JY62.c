//#include "stm32f10x.h"
//#include "JY62.h"

//static uint8_t buffer[10];
//static volatile uint8_t flags = 0;
//static uint8_t counter = 0;
//extern float Pitch,Roll,Yaw;
//	
//	
//void USART1_IRQHandler(void)
//{
//	if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
//	{
//		uint8_t ch = USART_ReceiveData(USART1);
//		jy62_Receive_Data(ch);
//		
//		
//		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
//		
//	}
//	
//}




//void jy62_Receive_Data(uint8_t com_data)
//{
//	  buffer[counter] =   com_data;
//	 
//	   if(buffer[0] != 0x53) counter = 0;
//    else
//    {
//        counter++;
//        flags = 0x00;
//    }

//    if(counter == 10)
//    {
//        counter = 0;
//        buffer[0] = 0x00;
//        Roll = ((float) ((uint16_t) buffer[2] << 8 | (uint16_t) buffer[1])) / 32768.0f * 180.0f;
//        Pitch = ((float) ((uint16_t) buffer[4] << 8 | (uint16_t) buffer[3])) / 32768.0f * 180.0f;
//        Yaw = ((float) ((uint16_t) buffer[6] << 8 | (uint16_t) buffer[5])) / 32768.0f * 180.0f;
//        flags = 0x01;
//    }

//}
