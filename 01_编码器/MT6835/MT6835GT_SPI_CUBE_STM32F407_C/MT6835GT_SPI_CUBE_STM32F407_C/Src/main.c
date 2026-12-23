/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  ** This notice applies to any and all portions of this file
  * that are not between comment pairs USER CODE BEGIN and
  * USER CODE END. Other portions of this file, whether 
  * inserted by the user or by software development tools
  * are owned by their respective copyright owners.
  *
  * COPYRIGHT(c) 2020 STMicroelectronics
  *
  * Redistribution and use in source and binary forms, with or without modification,
  * are permitted provided that the following conditions are met:
  *   1. Redistributions of source code must retain the above copyright notice,
  *      this list of conditions and the following disclaimer.
  *   2. Redistributions in binary form must reproduce the above copyright notice,
  *      this list of conditions and the following disclaimer in the documentation
  *      and/or other materials provided with the distribution.
  *   3. Neither the name of STMicroelectronics nor the names of its contributors
  *      may be used to endorse or promote products derived from this software
  *      without specific prior written permission.
  *
  * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
  * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
  * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
  * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
  * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
  * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
  * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
  * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
  * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "bsp_Key.h"
#include "math.h"
uint8_t ReadMT6835(uint16_t add);
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
SPI_HandleTypeDef hspi1;

UART_HandleTypeDef huart1;

/* USER CODE BEGIN PV */
#define READANGLECOMMAND 0xA000
#define READCOMMAND 0x3000
#define WRITECOMMAND 0x6000	 
#define TOEEPROMCOMMAND 0xC000
#define WRITEZEROCOMMAND 0x5000	 

#define BuzzerON() HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_SET);///
#define BuzzerOFF() HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET);///
#define LEDGREENON() HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, GPIO_PIN_RESET);///
#define LEDGREENOFF() HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, GPIO_PIN_SET);///
#define LEDREDON() HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_RESET);///
#define LEDREDOFF() HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_SET);///

#define CSN_Low() HAL_GPIO_WritePin(MT68XX_CSN_GPIO_Port, MT68XX_CSN_Pin, GPIO_PIN_RESET);///CSN LOW
#define CSN_High() HAL_GPIO_WritePin(MT68XX_CSN_GPIO_Port, MT68XX_CSN_Pin, GPIO_PIN_SET);///CSN HIGHT
#define RBUFFSIZE 10
uint16_t RBuf[RBUFFSIZE]={1,2,3,4,5,6,7,8,9,10};
unsigned int Angle = 0;
uint32_t AngleIn21bits = 0;
uint8_t Spi_TxData[4]={0x83,0xff,0xff,0xff};///////03 04 05 寄存器存角度
uint8_t Spi_pRxData[4]={0};
//crc8 table X8+X2+X+1
uint8_t Crc8Table[256]=
{
0x0,0x7,0xe,0x9,0x1c,0x1b,0x12,0x15,0x38,0x3f,0x36,0x31,0x24,0x23,0x2a,0x2d,
0x70,0x77,0x7e,0x79,0x6c,0x6b,0x62,0x65,0x48,0x4f,0x46,0x41,0x54,0x53,0x5a,0x5d,
0xe0,0xe7,0xee,0xe9,0xfc,0xfb,0xf2,0xf5,0xd8,0xdf,0xd6,0xd1,0xc4,0xc3,0xca,0xcd,
0x90,0x97,0x9e,0x99,0x8c,0x8b,0x82,0x85,0xa8,0xaf,0xa6,0xa1,0xb4,0xb3,0xba,0xbd,
0xc7,0xc0,0xc9,0xce,0xdb,0xdc,0xd5,0xd2,0xff,0xf8,0xf1,0xf6,0xe3,0xe4,0xed,0xea,
0xb7,0xb0,0xb9,0xbe,0xab,0xac,0xa5,0xa2,0x8f,0x88,0x81,0x86,0x93,0x94,0x9d,0x9a,
0x27,0x20,0x29,0x2e,0x3b,0x3c,0x35,0x32,0x1f,0x18,0x11,0x16,0x3,0x4,0xd,0xa,
0x57,0x50,0x59,0x5e,0x4b,0x4c,0x45,0x42,0x6f,0x68,0x61,0x66,0x73,0x74,0x7d,0x7a,
0x89,0x8e,0x87,0x80,0x95,0x92,0x9b,0x9c,0xb1,0xb6,0xbf,0xb8,0xad,0xaa,0xa3,0xa4,
0xf9,0xfe,0xf7,0xf0,0xe5,0xe2,0xeb,0xec,0xc1,0xc6,0xcf,0xc8,0xdd,0xda,0xd3,0xd4,
0x69,0x6e,0x67,0x60,0x75,0x72,0x7b,0x7c,0x51,0x56,0x5f,0x58,0x4d,0x4a,0x43,0x44,
0x19,0x1e,0x17,0x10,0x5,0x2,0xb,0xc,0x21,0x26,0x2f,0x28,0x3d,0x3a,0x33,0x34,
0x4e,0x49,0x40,0x47,0x52,0x55,0x5c,0x5b,0x76,0x71,0x78,0x7f,0x6a,0x6d,0x64,0x63,
0x3e,0x39,0x30,0x37,0x22,0x25,0x2c,0x2b,0x6,0x1,0x8,0xf,0x1a,0x1d,0x14,0x13,
0xae,0xa9,0xa0,0xa7,0xb2,0xb5,0xbc,0xbb,0x96,0x91,0x98,0x9f,0x8a,0x8d,0x84,0x83,
0xde,0xd9,0xd0,0xd7,0xc2,0xc5,0xcc,0xcb,0xe6,0xe1,0xe8,0xef,0xfa,0xfd,0xf4,0xf3,
};
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_SPI1_Init(void);
static void MX_USART1_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
 
#if 1
#pragma import(__use_no_semihosting)             
            
struct __FILE 
{ 
	int handle; 
}; 

FILE __stdout;       
void _sys_exit(int x) 
{ 
	x = x; 
} 
int fputc(int ch, FILE *f)
{ 	
	while((USART1->SR&0X40)==0);
	USART1->DR = (uint8_t) ch;      
	return ch;
}
#endif
/************************************************************
Function: void WriteMT6835(u16 add,u16 data)
Description:write register of MT6828
Author: Joe
Version:V0.1
Input:address data 
Output: none
Return: none
History: 
1.Joe 2021.04.07 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
void WriteMT6835(uint16_t add,uint8_t data)
{
	uint16_t temp = 0;

	uint8_t pTxData[3]={0,0,0},pRxData[3]={0,0,0};
	
	temp = (add&0x0FFF)|WRITECOMMAND; 
	pTxData[0] = (uint8_t)(temp>>8);
	pTxData[1] = (uint8_t)temp;
	pTxData[2] = data;
	
	CSN_Low();	
	HAL_SPI_TransmitReceive(&hspi1, pTxData,pRxData,3, 0xffff);
	CSN_High();
}
/************************************************************
Function: Write2EEProm(void)
Description:write all changed data to eeprom
Author: Joe
Version:V0.1
Input:none
Output: none
Return: none
History: 
1.Joe 2021.04.07 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
void Write2EEProm(void)
{
	uint16_t data = 0;
	uint16_t temp = 0;

	uint8_t pTxData[3]={0,0,0},pRxData[3]={0,0,0};
	
	LEDGREENOFF();//灭-绿灯
	
	HAL_Delay(100);//写完数据后先延时才能写EEPROM，要不零点就不对
	//wirte to eeprom
	temp = (0x00&0x0FFF)|TOEEPROMCOMMAND;
	pTxData[0] = (uint8_t)(temp>>8);
	pTxData[1] = (uint8_t)temp;
	pTxData[2] = data;
	
	CSN_Low();	
	HAL_SPI_TransmitReceive(&hspi1, pTxData,pRxData,3, 0xffff);
	CSN_High();
	if(0x55==pRxData[2])
	{
		LEDGREENON();//亮-绿灯
	}
	HAL_Delay(1000);
	HAL_Delay(1000);
	HAL_Delay(1000);
	HAL_Delay(1000);
	HAL_Delay(1000);
	BuzzerON();//蜂鸣器响
	HAL_Delay(1000);
    LEDGREENOFF();//灭-绿灯	
	BuzzerOFF();//蜂鸣器灭
}

void Write2EEProm_Command(void)
{
	LEDGREENOFF();//灭-绿灯
	HAL_Delay(100);//写完数据后先延时才能写EEPROM，要不零点就不对
	//earse eeprom
    WriteMT6835(0x110,0xA9);
	WriteMT6835(0x111,0x0A);
	HAL_Delay(100);
	//wirte to eeprom
	WriteMT6835(0x110,0xA9);
	WriteMT6835(0x111,0x05);
	
	HAL_Delay(1000);
	HAL_Delay(1000);
	HAL_Delay(1000);
	HAL_Delay(1000);
	HAL_Delay(1000);
	HAL_Delay(1000);

	if(0xb0==(ReadMT6835(0x112)&0xF0))
	{
		LEDGREENON();//亮-绿灯
	}
}
/************************************************************
Function: WriteZeroPoint()
Description:current angle write to zero position
Author: Joe
Version:V0.1
Input:none
Output: none
Return: none
History: 
1.Joe 2021.04.07 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
void WriteZeroPoint(void)
{
	uint16_t data = 0;
	uint16_t temp = 0;
	uint8_t pTxData[3]={0,0,0},pRxData[3]={0,0,0};
	
	LEDGREENOFF();//灭-绿灯	
	HAL_Delay(10);//写完数据后先延时才能写EEPROM，要不零点就不对
	//wirte to eeprom
	temp = (0x00&0x0FFF)|WRITEZEROCOMMAND;
	pTxData[0] = (uint8_t)(temp>>8);
	pTxData[1] = (uint8_t)temp;
	pTxData[2] = data;
	
	CSN_Low();	
	HAL_SPI_TransmitReceive(&hspi1, pTxData,pRxData,3, 0xffff);
	CSN_High();
	if(0x55==pRxData[2])
	{
		LEDGREENON();//亮-绿灯
	}
}


/************************************************************
Function: ReadMT6835(u16 add)
Description:read one register
Author: Joe
Version:V0.1
Input:add：address of register
Output: none
Return: none
History: 
1.Joe 2021.04.07 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
uint8_t ReadMT6835(uint16_t add)
{
	uint8_t pTxData[3]={0,0,0},pRxData[3]={0,0,0};
	
	CSN_High();
	
	add=((add&0x0FFF)|READCOMMAND);
	pTxData[0]=(uint8_t)(add>>8);
	pTxData[1]=(uint8_t)(add>>0);
	pTxData[2]=(uint8_t)(add>>0);	
	
	CSN_Low();	
	HAL_SPI_TransmitReceive(&hspi1, pTxData,pRxData,3, 0xffff);
	CSN_High();
	
	return(pRxData[2]);
}
/************************************************************
Function: ReadAngle
Description: read angle data from register 0x03 0x04 0x05
Author: Joe
Version:V0.1
Input: none
Output: none
Return: angle in 21 ibts
History: 
1.Joe 2021.04.06 build this moudle
2.Joe 2021.05.21 use for 6835 21bits
2.<author> <time> <version > <desc>
***********************************************************/
uint32_t ReadAngle(void)//pow(2,21)
{
	uint32_t register03 = 0,register04 = 0,register05 = 0,register06 = 0, angle = 0;
	uint16_t add=0x03;
 uint8_t pTxData[3]={0,0,0},pRxData[3]={0,0,0};
	//读角度必须只能给一个下降沿，如果给三个就得到三个不同的时刻的角度
	
	
	
	CSN_High();
	CSN_Low();	
  add = 0x03;
	add=((add&0x0FFF)|READCOMMAND);
	pTxData[0]=(uint8_t)(add>>8);
	pTxData[1]=(uint8_t)(add>>0);
	pTxData[2]=(uint8_t)(add>>0);	
	HAL_SPI_TransmitReceive(&hspi1, pTxData,pRxData,3, 0xffff);
	register03 = pRxData[2];
 	
  add = 0x04;
	add=((add&0x0FFF)|READCOMMAND);
	pTxData[0]=(uint8_t)(add>>8);
	pTxData[1]=(uint8_t)(add>>0);
	pTxData[2]=(uint8_t)(add>>0);	
	HAL_SPI_TransmitReceive(&hspi1, pTxData,pRxData,3, 0xffff);
	register04 = pRxData[2];
	
  add = 0x05;
	add=((add&0x0FFF)|READCOMMAND);
	pTxData[0]=(uint8_t)(add>>8);
	pTxData[1]=(uint8_t)(add>>0);
	pTxData[2]=(uint8_t)(add>>0);	
	HAL_SPI_TransmitReceive(&hspi1, pTxData,pRxData,3, 0xffff);
	register05 = pRxData[2];
	
  add = 0x06;
	add=((add&0x0FFF)|READCOMMAND);
	pTxData[0]=(uint8_t)(add>>8);
	pTxData[1]=(uint8_t)(add>>0);
	pTxData[2]=(uint8_t)(add>>0);	
	HAL_SPI_TransmitReceive(&hspi1, pTxData,pRxData,3, 0xffff);
	register06 = pRxData[2];
	
	CSN_High();

	angle = ((register03<<16)|(register04<<8)|(register05));
	angle >>= 3;
	
	return(angle);
}
/************************************************************
Function:  uint32_t ReadAngle_Burst_16bits(void)
Description: 返回21位绝对值角度，用8位宽
Author: Joe
Version:V0.1
Input: none
Output: none
Return: int
History: 
1.Joe 2021.05.25 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
uint32_t ReadAngle_Burst_8bits(void)//pow(2,21)
{
	uint32_t angle = 0;	//READANGLECOMMAND
	uint8_t pTxData[6]={0xA0,0X03,0,0,0,0},pRxData[6]={0,0,0};
	
	CSN_High();
	CSN_Low();	
	HAL_SPI_TransmitReceive(&hspi1, pTxData,pRxData,6, 0xffff);//SPI 8bits，84/8=10M时钟，读完03040506用10us，F407时钟168MHz，
	CSN_High();
	
	angle = ((pRxData[2]<<16)|(pRxData[3]<<8)|(pRxData[4]));
	angle >>= 3;
	
	return(angle);
}
/************************************************************
Function:  uint32_t ReadAngle_Burst_16bits(void)
Description: 返回21位绝对值角度，用16位宽
Author: Joe
Version:V0.1
Input: none
Output: none
Return: int
History: 
1.Joe 2021.05.25 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
uint32_t ReadAngle_Burst_16bits(void)//pow(2,21)
{//16bits数据，低8位先发，再发高8位，最高位先发
	uint32_t angle = 0;	//READANGLECOMMAND
	uint8_t pTxData[6]={0x03,0xA0,0,0,0,0},pRxData[6]={0,0,0};	
	
	CSN_High();
	CSN_Low();	
	HAL_SPI_TransmitReceive(&hspi1, pTxData,pRxData,3, 0xffff);//SPI 16bits，84/8=10M时钟，读完03040506用8.5us，F407时钟168MHz，
	CSN_High();//SPI 16bits，24/2=12M时钟，读完03040506用16us，F407时钟48MHz，
	//先收低8位，再收高8位，所以收到的顺序应该是04 03 06 05
	angle = ((pRxData[3]<<16)|(pRxData[2]<<8)|(pRxData[5]));
	angle >>= 3;
	
	return(angle);
}
/************************************************************
Function:   Crc(uint8_t *ptr, uint8_t len)
Description: X8+X2+X+1
Author: Joe
Version:V0.1
Input: none
Output: none
Return: int
History: 
1.Joe 2021.05.25 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
uint8_t Crc(uint8_t *ptr, uint8_t len)
{
	uint8_t i; 
	uint8_t crc=0x00;/* 计算的初始crc值，也存放结果 */ 
 
	while(len--)
	{
		crc ^= *ptr++;  /* 每次先与需要计算的数据异或,计算完指向下一数据 */  
		
		for (i=8; i>0; --i)   /* 下面这段计算过程与计算一个字节crc一样 */  
		{ 
			if (crc & 0x80)
			{
				crc = (crc << 1) ^ 0x07;////////多项式//这里的CRC是存的是异或后的数值
			}   
			else
			{
				crc = (crc << 1);//这里的CRC是存的是异或后的数值
			}    
		}
	}
	return (crc); 
}


uint8_t Crc_Table(uint8_t *ptr, uint8_t len)
{
	uint8_t crc=0x00;/* 计算的初始crc值，也存放结果 */ 
 
	while(len--)
	{
		crc ^= *ptr++;  /* 每次先与需要计算的数据异或,计算完指向下一数据 */  
		crc = Crc8Table[crc];
	}
	return (crc); 
}

/************************************************************
Function: uint32_t ReadAngleInformation(void)
Description: read 6835 
Author: Joe
Version:V0.1
Input: x,y,add 
Output: none
Return: angle and crc 
History: 
1.Joe 2021.05.25 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
uint32_t ReadAngleInformation(void)
{
	uint8_t MT6835Register[4] ={0,0,0,0};
	uint32_t angle = 0;
	
	MT6835Register[0] = ReadMT6835(0x03);
	MT6835Register[1] = ReadMT6835(0x04);
	MT6835Register[2] = ReadMT6835(0x05);
    MT6835Register[3] = ReadMT6835(0x06);	
//	
	angle = (( MT6835Register[3]<<24)|(MT6835Register[0]<<16)|(MT6835Register[1]<<8)|(MT6835Register[2]));
//	
	//if(Crc(MT6835Register,3)== MT6835Register[3])
	if(Crc_Table(MT6835Register,3)== MT6835Register[3])
	{
	    printf("%.2f\r\n",((angle&0x00ffffff)>>3)*360.0/pow(2,21));
//		printf("%d\r\n",(angle&0x00ffffff)>>3);
//	    printf("%x\r\n",MT6835Register[0]);
	}
	else
	{
	    printf("CRC Error\r\n");
	}
	return(angle);
}
/************************************************************
Function: void PrintAllConfig(void)
Description: print all configuration of MT6828
Author: Joe
Version:V0.1
Input: x,y,add 
Output: none
Return: none
History: 
1.Joe 2021.04.07 build this moudle
2.<author> <time> <version > <desc>
***********************************************************/
void PrintAllConfig(void)
{
    uint16_t i=0;
	for(i=0;i<=0x154;i++)
	{
		printf("0x%x=%x\r\n",i,ReadMT6835(i));
	}
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
uint8_t key = KEYNONE;

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  Key_Init();
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_SPI1_Init();//
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
    LEDGREENOFF();
	LEDREDOFF();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

   HAL_Delay(500);// 上电一定要延时100ms以上才能操作寄存器
  
  while (1)
  {  
	    key=KeySCan();
	
	    if(KEY0==key)
		{
		    WriteMT6835(0x001 ,0x33);
			  WriteZeroPoint();
			//Write2EEProm();//只能写0XD3以前的
			  Write2EEProm_Command();
			  LEDREDON();
		}
		else if(KEY1==key)
		{
		    printf("%x\r\n",ReadMT6835(0x000));
			printf("%.2f\r\n",ReadAngle()*360.0/2097152);
			LEDREDOFF();
		}
		else if(KEY2==key)
		{
			PrintAllConfig();
		}
	//  ReadMT6835(0x03);
	  printf("%d\r\n",ReadAngle()*360/0x1fffff);
	  printf("%.2f\r\n",ReadAngle_Burst_8bits()*360.0/0x1fffff);
	//  printf("%d\r\n",ReadAngle_Burst_16bits());
	//  ReadAngleInformation();

	   
   

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /**Configure the main internal regulator output voltage 
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
  /**Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /**Initializes the CPU, AHB and APB busses clocks 
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_64;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * @brief USART1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART1_UART_Init(void)
{

  /* USER CODE BEGIN USART1_Init 0 */

  /* USER CODE END USART1_Init 0 */

  /* USER CODE BEGIN USART1_Init 1 */

  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART1_Init 2 */

  /* USER CODE END USART1_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOF, BUZZER_Pin|LED_RED_Pin|LED_GREEN_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(MT68XX_CSN_GPIO_Port, MT68XX_CSN_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : BUZZER_Pin LED_RED_Pin LED_GREEN_Pin */
  GPIO_InitStruct.Pin = BUZZER_Pin|LED_RED_Pin|LED_GREEN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOF, &GPIO_InitStruct);

  /*Configure GPIO pin : MT68XX_CSN_Pin */
  GPIO_InitStruct.Pin = MT68XX_CSN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(MT68XX_CSN_GPIO_Port, &GPIO_InitStruct);

}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{ 
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
