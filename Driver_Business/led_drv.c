#include    "stm32f1xx_hal.h"
#include    "led_drv.h"

typedef struct
{
    GPIO_TypeDef *ledGpioPort;         //LED对应IO口
    uint32_t ledGpioPin;          //LED对应引脚
}led_t;

static const led_t s_ledTable[] = 
{                                                       //LED初始化面板数据表
    {GPIOA, GPIO_PIN_8},
    {GPIOE, GPIO_PIN_6},
    {GPIOF, GPIO_PIN_6}
};

#define LED_TABLE_MAX_SIZE (sizeof(s_ledTable) / sizeof(s_ledTable[0])) // 按键表大小

/**
 ************************************************
 * @brief   LED驱动初始化
 * @param   none
 * @return  none
 ************************************************
 */
void LedDrvInit(void)
{
    GPIO_InitTypeDef ledInitStruct = {0};
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOE_CLK_ENABLE();
    __HAL_RCC_GPIOF_CLK_ENABLE();
    for (uint8_t i = 0; i < LED_TABLE_MAX_SIZE; i++)
    {
        ledInitStruct.Pin = s_ledTable[i].ledGpioPin;
        ledInitStruct.Mode = GPIO_MODE_OUTPUT_PP;
        ledInitStruct.Pull = GPIO_NOPULL;
        ledInitStruct.Speed = GPIO_SPEED_FREQ_LOW;
        HAL_GPIO_Init(s_ledTable[i].ledGpioPort, &ledInitStruct);
    } 
}

/**
 ************************************************
 * @brief   打开LED
 * @param   led_num: LED编号
 * @return  none
 ************************************************
 */
void TurnOnLed(uint8_t led_num)
{
    HAL_GPIO_WritePin(s_ledTable[led_num].ledGpioPort,s_ledTable[led_num].ledGpioPin, GPIO_PIN_SET); // 打开LED
}

/**
 * ***********************************************
 * @brief   关闭LED
 * @param   led_num: LED编号
 * @return  none
 * ***********************************************
 */
void TurnOffLed(uint8_t led_num)
{
    HAL_GPIO_WritePin(s_ledTable[led_num].ledGpioPort,s_ledTable[led_num].ledGpioPin, GPIO_PIN_RESET); // 关闭LED
}

/**
 * ***********************************************
 * @brief   切换LED状态
 * @param   led_num: LED编号
 * @return  none
 * ***********************************************
 */
void ToggleLed(uint8_t led_num)
{
    HAL_GPIO_TogglePin(s_ledTable[led_num].ledGpioPort, s_ledTable[led_num].ledGpioPin);
}
