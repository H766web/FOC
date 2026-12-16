#ifndef __BSP_KEY_H
#define __BSP_KEY_H
#include "stm32f4xx_hal.h"
#include <main.h>

#define KEYNONE  0x00

#define KEY0  0x02
#define KEY1  0x04
#define KEY2  0x08

void Key_Init(void);
uint8_t KeySCan(void);

#endif /* __BSP_KEY_H */

