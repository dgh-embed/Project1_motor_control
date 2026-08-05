/**
 * @file    Encoder.c
 * @brief   EC11 旋转编码器驱动实现
 *          采用外部中断方式检测旋转方向，实时更新 PWM 值
 */
#include "Encoder.h"
#include "Motor.h"

/* 当前 PWM 值 */
static int16_t encoder_pwm = 0;

/* 上一次 CLK 引脚状态 */
static uint8_t last_clk = 1;

/**
  * @brief  初始化编码器
  */
void Encoder_Init(void)
{
    /* PA0(CLK) 和 PA1(DT) 已在 gpio.c 中配置为输入 + 上拉 */
    /* 使能 EXTI 中断线 0 (对应 PA0) */
    HAL_NVIC_SetPriority(EXTI0_IRQn, 2, 0);
    HAL_NVIC_EnableIRQ(EXTI0_IRQn);

    encoder_pwm = 0;
    last_clk = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
}

/**
  * @brief  EXTI 中断回调：检测旋转方向，更新 PWM
  */
void Encoder_EXTI_Callback(void)
{
    uint8_t current_clk = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_0);
    uint8_t current_dt = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1);

    /* CLK 下降沿检测 (1 -> 0) */
    if (last_clk == 1 && current_clk == 0)
    {
        if (current_dt != current_clk)
        {
            /* 顺时针旋转：B 相在 A 相前面 */
            encoder_pwm += ENCODER_STEP;
        }
        else
        {
            /* 逆时针旋转：B 相在 A 相后面 */
            encoder_pwm -= ENCODER_STEP;
        }

        /* 限幅 */
        if (encoder_pwm > ENCODER_PWM_MAX) encoder_pwm = ENCODER_PWM_MAX;
        if (encoder_pwm < ENCODER_PWM_MIN) encoder_pwm = ENCODER_PWM_MIN;

        /* 实时更新电机速度 */
        Motor_SetSpeed(encoder_pwm);
    }

    last_clk = current_clk;
}

/**
  * @brief  获取当前 PWM 值
  */
int16_t Encoder_GetPWM(void)
{
    return encoder_pwm;
}
