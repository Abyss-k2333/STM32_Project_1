#ifndef __KEY_DRV_H
#define __KEY_DRV_H

#include    <stdint.h>

typedef enum
{
    KEY1 = 0,
    KEY2 = 1,
    KEY3 = 2,
    KEY4 = 3,
    KEY_NUM = 4
} KeyNum_t;

#define KEY1_SHORT_PRESS_VALUE  1
#define KEY2_SHORT_PRESS_VALUE  2
#define KEY3_SHORT_PRESS_VALUE  3
#define KEY4_SHORT_PRESS_VALUE  4
#define KEY1_LONG_PRESS_VALUE   5
#define KEY2_LONG_PRESS_VALUE   6
#define KEY3_LONG_PRESS_VALUE   7
#define KEY4_LONG_PRESS_VALUE   8
#define KEY1_TWICE_PRESS_VALUE   9
#define KEY2_TWICE_PRESS_VALUE   10
#define KEY3_TWICE_PRESS_VALUE   11
#define KEY4_TWICE_PRESS_VALUE   12

void KeyDrvInit(void);
uint8_t ReadKeyState(KeyNum_t key_num);
uint8_t Scan_Keys(KeyNum_t key_num);
uint8_t getKeyValue(void);

#endif
