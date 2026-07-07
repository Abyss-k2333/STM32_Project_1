#include    "stdbool.h"
#include    "stm32f1xx_hal.h"
#include    "key_drv.h"
#include    "led_drv.h"

#define KEY_TABLE_MAX_SIZE (sizeof(s_keyGpioTable) / sizeof(s_keyGpioTable[0])) // 按键表大小

#define KEY_PRESSED     1    
#define KEY_RELEASED    0

#define KEY_SHORT_PRESS_VALUE       1
#define KEY_LONG_PRESS_VALUE        5
#define KEY_DEBOUNCE_PRESS_VALUE    9

#define KEY_DEBOUNCE_TIME_MS 10 // 按键去抖动时间，单位为毫秒
#define KEY_LONG_PRESS_TIME_MS 1000 // 长按时间，单位为毫秒
#define KEY_TWICE_PRESS_INTERVAL_MS 200 // 双击间隔时间，单位为毫秒

typedef enum
{
    KEY_STATE_RELEASE = 0,
    KEY_STATE_DEBOUNCING,
    KEY_STATE_PRESSED,
    KEY_STATE_WAIT,
} KeyState_t;

typedef struct
{
    GPIO_TypeDef *keyGpioPort;         //按键对应IO口
    uint32_t keyGpioPin;          //按键对应引脚
}KeyGpio_t;

const KeyGpio_t s_keyGpioTable[] = 
{                                                       //按键初始化面板数据表
    { GPIOA, GPIO_PIN_0 },
    { GPIOG, GPIO_PIN_13 },
    { GPIOG, GPIO_PIN_14 },
    { GPIOG, GPIO_PIN_15 }
};

static KeyState_t g_Key_state[KEY_TABLE_MAX_SIZE] = {KEY_STATE_RELEASE}; // 按键状态变量，初始状态为释放(重点！需要给每个按键一个独立的状态变量)
static uint8_t g_Key_twice_press_flag = 0; // 按键双击标志变量，0表示没有双击，1表示已双击

/**
 * ***************************************************
 * @brief   初始化按键驱动程序
 * @param   无
 * @return  无
 * ***************************************************
 */
void KeyDrvInit(void)
{
    GPIO_InitTypeDef keyInitStruct = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOG_CLK_ENABLE();
    for (KeyNum_t i = KEY1; i < KEY_TABLE_MAX_SIZE; i++)
    {
        keyInitStruct.Pin = s_keyGpioTable[i].keyGpioPin;
        keyInitStruct.Mode = GPIO_MODE_INPUT;
        keyInitStruct.Pull = GPIO_NOPULL;
        keyInitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(s_keyGpioTable[i].keyGpioPort, &keyInitStruct);
    }   
}

/**
 * ***************************************************
 * @brief   读取指定按键的状态
 * @param   无
 * @return  无
 * ***************************************************
 */
uint8_t ReadKeyState(KeyNum_t key_num)
{
    if(HAL_GPIO_ReadPin(s_keyGpioTable[key_num].keyGpioPort, s_keyGpioTable[key_num].keyGpioPin) == RESET)
    {
        return KEY_PRESSED;
    }
    return KEY_RELEASED;
}

/**
 * ***************************************************
 * @brief   扫描按键状态，采用状态机实现去抖动、长按和双击功能
 * @param   无
 * @return  无
 * ***************************************************
 */
uint8_t Scan_Keys(KeyNum_t key_num)
{
    static uint64_t key_scan_tick = 0; // 上次扫描时间戳

    switch (g_Key_state[key_num])
    {
        case KEY_STATE_RELEASE:
            if (ReadKeyState(key_num) != KEY_PRESSED) // 确认按键状态
            {
                break;
            }
            g_Key_state[key_num] = KEY_STATE_DEBOUNCING; // 进入去抖动状态
            key_scan_tick = HAL_GetTick(); // 记录按键按下的时间戳
            break;
        case KEY_STATE_DEBOUNCING:
            if (HAL_GetTick() - key_scan_tick < KEY_DEBOUNCE_TIME_MS) // 判断是否达到去抖动时间
            {
                break;
            }
            if (ReadKeyState(key_num) != KEY_PRESSED) // 确认按键状态
            {
                g_Key_state[key_num] = KEY_STATE_RELEASE; // 仍然是释放状态，回到初始状态
                break;
            }
            else
            {
                g_Key_state[key_num] = KEY_STATE_PRESSED; // 进入按下状态
            }
            break;
        case KEY_STATE_PRESSED:
            if (ReadKeyState(key_num) != KEY_RELEASED) // 判断按键是否释放
            {
                break;
            }
            if (g_Key_twice_press_flag == 0)
            {
                if (HAL_GetTick() - key_scan_tick >= KEY_LONG_PRESS_TIME_MS) // 判断是否为长按
                {
                    g_Key_state[key_num] = KEY_STATE_RELEASE; // 回到初始状态
                    return key_num + KEY_LONG_PRESS_VALUE; // 返回长按值
                }
                else
                {
                    g_Key_state[key_num] = KEY_STATE_WAIT; // 进入等待状态，等待可能的双击
                    key_scan_tick = HAL_GetTick(); // 记录按键释放的时间戳
                }
            }
            if (g_Key_twice_press_flag == 1)
            {
                g_Key_twice_press_flag = 0; // （重点！）清除双击标志
                g_Key_state[key_num] = KEY_STATE_RELEASE; // 回到初始状态
                return key_num + KEY_DEBOUNCE_PRESS_VALUE; // 返回双击值
            }
            break;
        case KEY_STATE_WAIT:
            if (HAL_GetTick() - key_scan_tick >= KEY_TWICE_PRESS_INTERVAL_MS)
            {
                g_Key_state[key_num] = KEY_STATE_RELEASE; // 回到初始状态
                return key_num + KEY_SHORT_PRESS_VALUE; // 返回短按值
            }
            else
            {
                if(ReadKeyState(key_num) == KEY_PRESSED)    // 确认按键是否再次按下
                {
                    g_Key_twice_press_flag = 1; // 设置双击标志
                    g_Key_state[key_num] = KEY_STATE_DEBOUNCING; // 进入去抖动状态，等待双击的去抖动
                    key_scan_tick = HAL_GetTick(); // （重点！）记录按键再次按下的时间戳
                }
            }
            break;
        default:
            break;
    }
    return 0;
}

uint8_t getKeyValue(void)
{
    uint8_t keyValue = 0;
    for (KeyNum_t i = KEY1; i < KEY_TABLE_MAX_SIZE; i++)
    {
        keyValue = Scan_Keys(i);
        if(keyValue != 0)
        {
            return keyValue;
        }
    }
    return 0;
}
