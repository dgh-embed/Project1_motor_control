/**
 * @file    Encoder.h
 * @brief   EC11 旋转编码器驱动接口
 *          引脚：PA0=CLK(A相), PA1=DT(B相)
 *          功能：旋转调节电机 PWM 速度 (-1000~+1000，支持正反转)
 */
#ifndef __ENCODER_H__
#define __ENCODER_H__

#include "main.h"

/* 编码器参数 */
#define ENCODER_STEP        10      /* 每转一格改变的 PWM 值 */
#define ENCODER_PWM_MIN     -1000  /* PWM 最小值 (反转最大) */
#define ENCODER_PWM_MAX     1000    /* PWM 最大值 (正转最大) */

/**
  * @brief  初始化编码器：配置 GPIO + EXTI
  */
void Encoder_Init(void);

/**
  * @brief  获取当前 PWM 值
  * @retval 当前 PWM 值 (-1000~+1000，负数表示反转)
  */
int16_t Encoder_GetPWM(void);

/**
  * @brief  EXTI 中断回调（在 stm32f1xx_it.c 中调用）
  */
void Encoder_EXTI_Callback(void);

#endif /* __ENCODER_H__ */
