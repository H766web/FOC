#include "bsp_Key.h"
//#include "bsp_Buzzer.h"
#define LEFT_Pin GPIO_PIN_2
#define LEFT_GPIO_Port GPIOE

#define DOWN_Pin GPIO_PIN_3
#define DOWN_GPIO_Port GPIOE

#define RIGHT_Pin GPIO_PIN_4
#define RIGHT_GPIO_Port GPIOE

#define KEYDOWNSTATE    HAL_GPIO_ReadPin(DOWN_GPIO_Port,DOWN_Pin)
#define KEYLEFTSTATE    HAL_GPIO_ReadPin(LEFT_GPIO_Port,LEFT_Pin)
#define KEYRIGHTSTATE   HAL_GPIO_ReadPin(RIGHT_GPIO_Port,RIGHT_Pin)

/************************************************************
Function: Key_Init(void)
Description: initial key port 
Author: Joe
Version:V0.1
Input: none
Output: none
Return: none
History: 
1.Joe 2021.2.16 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
void Key_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */

  __HAL_RCC_GPIOE_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOE, LEFT_Pin|DOWN_Pin|RIGHT_Pin, GPIO_PIN_SET);

  /*Configure GPIO pins : LEFT_Pin  */
  GPIO_InitStruct.Pin = LEFT_Pin|DOWN_Pin|RIGHT_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOE, &GPIO_InitStruct);



}
/************************************************************
Function: uint8_t KeySCan(void)
Description: initial key port 
Author: Joe
Version:V0.1
Input: none
Output: none
Return: keyvalue 
History: 
1.Joe 2021.2.16 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
uint8_t KeySCan(void)// KEYLEFT==KeySCan()
{
  uint8_t keyvalue = KEYNONE; 
  uint16_t starttime = 0;

    if((RESET==KEYDOWNSTATE)||(RESET==KEYLEFTSTATE)||(RESET==KEYRIGHTSTATE))
    {
		if(RESET==KEYDOWNSTATE) 
        {
			HAL_Delay(20);
			while(RESET==KEYDOWNSTATE)
			{
				;
			}						
			keyvalue = KEY1; 
			//		BuzzerOn(1);
		}
        else if(RESET==KEYLEFTSTATE) 
        {
			HAL_Delay(20);
			while(RESET==KEYLEFTSTATE)
			{
				;
			}						
			keyvalue = KEY2; 
			//		BuzzerOn(1);
		}
        else if(RESET==KEYRIGHTSTATE) 
        {
			HAL_Delay(20);
			while(RESET==KEYRIGHTSTATE)
			{
				;
			}						
			keyvalue = KEY0; 
		}		
        else
        {
			keyvalue = KEYNONE;
		}					
    }
	else 
	{
		    keyvalue = KEYNONE;
	}
    
	
	return keyvalue;   
}

