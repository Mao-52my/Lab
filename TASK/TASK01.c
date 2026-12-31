#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "TASK01.h"
#include "CRCs.h"

extern osThreadId_t defaultTaskHandle;
extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim3;
extern osMessageQueueId_t Q1Handle;
extern UART_HandleTypeDef huart1;


volatile uint8_t mode_count = 0;
volatile uint16_t raw_inter = 0;
volatile float angle = 0;
volatile uint8_t key_last = 1;
volatile uint8_t key_now = 1;
volatile uint8_t key_last_state = 1;
volatile uint8_t key_time_count = 1;
volatile uint16_t ccr = 1500;
volatile uint16_t angle_uart = 0;


void Collect(void *argument)
{
	while(1)
	{
	  HAL_ADC_Start (&hadc1);
		if(HAL_ADC_PollForConversion (&hadc1 ,10) == HAL_OK )
		{
		raw_inter = HAL_ADC_GetValue (&hadc1 );
			angle = (float ) raw_inter * (180.0f / 4095.0f);
		}
		HAL_ADC_Stop (&hadc1 );
		
		
		key_now = HAL_GPIO_ReadPin (KEY_GPIO_Port,KEY_Pin );
		if(key_last == key_now)
		{
			if(key_time_count < 2)
			{
				key_time_count ++;
			}
		}
		else 
			{
				key_time_count = 1;
			}			
			//判断上传的电平是否为上边沿的变化，以上次的电平变化作为模式改变的依据
		if(key_last_state == 0 && key_last == 1 && key_time_count >= 2)
		{
			mode_count = (mode_count + 1) % 3;
		}
		key_last_state = key_last ;
		key_last = key_now ;
		vTaskDelay (10);
	}
}



 void Control(void *argument)
 {
	 TickType_t LastWakeTime = xTaskGetTickCount ();
	 while(1)
	 {
		 switch(mode_count )
		 {
			 case 0 :
				 ccr = 1500;
			 __HAL_TIM_SET_COMPARE (&htim3 ,TIM_CHANNEL_1 ,ccr );
			   vTaskDelayUntil (&LastWakeTime ,20);
			 break ;
			 
			 case 1 :
				 ccr = 500 + (uint16_t )(angle / 180.0f * 2000.0f);
			 __HAL_TIM_SET_COMPARE (&htim3 ,TIM_CHANNEL_1 ,ccr );
			 vTaskDelayUntil (&LastWakeTime ,20);
			 break;
			 
			 case 2 :
				 ccr = 500 + angle_uart *2000 / 180;
			 __HAL_TIM_SET_COMPARE (&htim3 ,TIM_CHANNEL_1 ,ccr );
			 vTaskDelayUntil (&LastWakeTime ,20);
				 break ;
	   }
   }
 }
 
 
 void Usart(void *argument)
 {
	 
	 while(1)
	 {
		 static uint8_t rx_frame[3];
	   static uint8_t tx_frame[3];
		 if(osMessageQueueGet (Q1Handle ,rx_frame ,NULL ,osWaitForever ) == osOK )
		 {
			 if(rx_frame [0] != 0xA5 || rx_frame [1] > 180)   continue ; 
			 if(CRC08_Verify (rx_frame,3) == 0)  continue ;
			 if(mode_count == 2)
			 {
				 angle_uart = rx_frame [1];
			 }
			 tx_frame [0] = rx_frame [0];
			 tx_frame [1] = rx_frame [1];
			 tx_frame [2] = rx_frame [2];
			 HAL_UART_Transmit (&huart1 ,tx_frame ,3 ,10);
		 }
	 }
 }
 
 
 void LED(void *argument)
 {
	 while(1)
	{
	 switch(mode_count )
	 {
		 case 0 :
  HAL_GPIO_TogglePin (LED_GPIO_Port ,LED_Pin );
   vTaskDelay (500);
		 break ;
		 
		 case 1:
			 HAL_GPIO_WritePin (LED_GPIO_Port ,LED_Pin ,GPIO_PIN_SET );
		 vTaskDelay (1000);
		 break ;
		 
		 case 2:
			 HAL_GPIO_TogglePin (LED_GPIO_Port ,LED_Pin );
   vTaskDelay (100);
		 break ;
	 }
  }
}
