/**
  * @file    Motor.c
  * @brief   TB6612 电机驱动模块实现
  *          依赖：MX_TIM3_Init() 已完成（TIM3_CH3 -> PB0 -> PWMA）
  */
#include "Motor.h"
#include "tim.h"
#include "gpio.h"

int16_t Motor_CurrentSpeed = 0;

/* 设置 IN1/IN2 方向，内部使用 */
static void Motor_SetDirection(uint8_t in1, uint8_t in2)
{
    HAL_GPIO_WritePin(GPIOA, Motor_IN1_Pin, in1 ? GPIO_PIN_SET : GPIO_PIN_RESET);  // IN1
    HAL_GPIO_WritePin(GPIOA, Motor_IN2_Pin, in2 ? GPIO_PIN_SET : GPIO_PIN_RESET);  // IN2
}

void Motor_Init(void)
{
    /* 启动 PWM 输出 (TIM3_CH3 -> PB0 -> PWMA) */
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);

    /* 使能 TB6612：STBY = 高 */
    HAL_GPIO_WritePin(Motor_STBY_GPIO_Port, Motor_STBY_Pin, GPIO_PIN_SET);

    /* 默认占空比 0，方向正转 */
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
    Motor_SetDirection(1, 0);
}

void Motor_SetSpeed(int16_t speed)
{
    /* 限幅到 [-MOTOR_PWM_MAX, +MOTOR_PWM_MAX] */
    if (speed > MOTOR_PWM_MAX)  speed = MOTOR_PWM_MAX;
    if (speed < -MOTOR_PWM_MAX) speed = -MOTOR_PWM_MAX;

    if (speed >= 0)
    {
        /* 正转：IN1=1, IN2=0 */
        Motor_SetDirection(1, 0);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, (uint16_t)speed);
    }
    else
    {
        /* 反转：IN1=0, IN2=1 */
        Motor_SetDirection(0, 1);
        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, (uint16_t)(-speed));
    }
    Motor_CurrentSpeed = speed;
}

void Motor_Stop(void)
{
    /* 占空比归零，方向 IN1=IN2=0 → 输出高阻，电机滑行 */
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);
    Motor_SetDirection(0, 0);
    Motor_CurrentSpeed = 0;
}

void Motor_Brake(void)
{
    /* IN1=IN2=1 → 输出短路刹车；同时占空比拉满以加快减速 */
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, MOTOR_PWM_MAX);
    Motor_SetDirection(1, 1);
    Motor_CurrentSpeed = 0;
}

int16_t Motor_GetSpeed(void)
{
    return Motor_CurrentSpeed;
}
