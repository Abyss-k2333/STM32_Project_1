#ifndef __LED_DRV_H
#define __LED_DRV_H

#include    <stdint.h>



#define LED0    0    //LED1的编号
#define LED1    1    //LED2的编号
#define LED2    2    //LED3的编号

void LedDrvInit(void);    //LED驱动初始化
void TurnOnLed(uint8_t led_num);    //打开LED
void TurnOffLed(uint8_t led_num);    //关闭LED
void ToggleLed(uint8_t led_num);    //切换LED状态

#endif
