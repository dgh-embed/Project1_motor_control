#ifndef __OLED_H__
#define __OLED_H__

#include "main.h"

/* OLED 屏幕参数 */
#define OLED_WIDTH      128
#define OLED_HEIGHT     64

/* OLED I2C 配置 */
#define OLED_I2C_ADDR   (0x3C << 1)
#define OLED_I2C_HANDLE  hi2c1

/* 函数声明 */
void OLED_Init(void);
void OLED_Clear(void);
void OLED_SetCursor(uint8_t x, uint8_t y);
void OLED_DisplayChar(char ch);
void OLED_DisplayString(char *str);

#endif /* __OLED_H__ */
