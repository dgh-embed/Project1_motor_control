/**
  * @file    Motor.h
  * @brief   TB6612 电机驱动模块接口
  *          封装 PWM 调速与方向控制，供 main.c 调用。
  */
#ifndef __MOTOR_H
#define __MOTOR_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

/* PWM 计数周期 = TIM3 Period(999) + 1 */
#define MOTOR_PWM_MAX   1000

/**
  * @brief  初始化电机驱动：启动 PWM 输出并使能 TB6612(STBY=高)
  * @note   需在 MX_TIM3_Init() 之后调用
  */
void Motor_Init(void);

/**
  * @brief  设置电机转速与方向
  * @param  speed: -MOTOR_PWM_MAX ~ +MOTOR_PWM_MAX
  *                正数正转，负数反转，0 自由停止
  *                超出范围会被自动限幅
  */
void Motor_SetSpeed(int16_t speed);

/**
  * @brief  自由停止：IN1=IN2=低，输出高阻，电机滑行
  */
void Motor_Stop(void);

/**
  * @brief  刹车：IN1=IN2=高，输出短路，电机急停
  */
void Motor_Brake(void);

/**
  * @brief  获取当前电机速度
  * @retval 当前速度值 (-MOTOR_PWM_MAX ~ +MOTOR_PWM_MAX)
  */
int16_t Motor_GetSpeed(void);

#ifdef __cplusplus
}
#endif

#endif /* __MOTOR_H */