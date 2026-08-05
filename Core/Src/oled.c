#include "oled.h"
#include "oled_font.h"
#include "i2c.h"
#include <string.h>

/* 显示缓冲区：128x64 像素 = 128*64/8 = 1024 字节 */
static uint8_t OLED_Buffer[OLED_WIDTH * OLED_HEIGHT / 8];

/* 当前光标位置（y 是页号 0~7） */
static uint8_t OLED_CursorX = 0;
static uint8_t OLED_CursorY = 0;

/**
  * @brief  发送一个命令字节到 OLED
  */
static void OLED_WriteCmd(uint8_t cmd)
{
    HAL_I2C_Mem_Write(&OLED_I2C_HANDLE, OLED_I2C_ADDR, 0x00, 1, &cmd, 1, 100);
}

/**
  * @brief  发送数据到 OLED
  */
static void OLED_WriteData(uint8_t *data, uint16_t len)
{
    HAL_I2C_Mem_Write(&OLED_I2C_HANDLE, OLED_I2C_ADDR, 0x40, 1, data, len, 100);
}

/**
  * @brief  更新屏幕：把缓冲区内容写入 OLED
  */
static void OLED_Update(void)
{
    for (uint8_t page = 0; page < OLED_HEIGHT / 8; page++)
    {
        OLED_WriteCmd(0xB0 + page);
        OLED_WriteCmd(0x00);
        OLED_WriteCmd(0x10);
        OLED_WriteData(&OLED_Buffer[page * OLED_WIDTH], OLED_WIDTH);
    }
}

/**
  * @brief  初始化 OLED 屏幕（SSD1315）
  */
void OLED_Init(void)
{
    HAL_Delay(200);

    OLED_WriteCmd(0xAE);
    OLED_WriteCmd(0xD5);
    OLED_WriteCmd(0x80);
    OLED_WriteCmd(0xA8);
    OLED_WriteCmd(0x3F);
    OLED_WriteCmd(0xD3);
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0x40);
    OLED_WriteCmd(0x8D);
    OLED_WriteCmd(0x14);
    OLED_WriteCmd(0x20);
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0xA1);
    OLED_WriteCmd(0xC8);
    OLED_WriteCmd(0xDA);
    OLED_WriteCmd(0x12);
    OLED_WriteCmd(0x81);
    OLED_WriteCmd(0xCF);
    OLED_WriteCmd(0xD9);
    OLED_WriteCmd(0xF1);
    OLED_WriteCmd(0xDB);
    OLED_WriteCmd(0x40);
    OLED_WriteCmd(0xA4);
    OLED_WriteCmd(0xA6);
    OLED_WriteCmd(0xAF);

    OLED_Clear();
    OLED_SetCursor(0, 0);
}

/**
  * @brief  清屏
  */
void OLED_Clear(void)
{
    memset(OLED_Buffer, 0, sizeof(OLED_Buffer));
    OLED_Update();
}

/**
  * @brief  设置光标位置
  * @param  x: 0~127 (列)
  * @param  y: 0~7   (页，每页 8 像素高)
  */
void OLED_SetCursor(uint8_t x, uint8_t y)
{
    OLED_CursorX = x;
    OLED_CursorY = y;
}

/**
  * @brief  在当前光标位置显示一个字符（7x10 像素）
  *         字体按行存储：每行 1 字节，bit6=最左像素，bit0=最右像素
  *         OLED 缓冲区按页存储：每字节 8 位 = 垂直 8 像素
  */
void OLED_DisplayChar(char ch)
{
    if (ch < 32 || ch > 126) return;
    if (OLED_CursorX > OLED_WIDTH - 7) return;
    if (OLED_CursorY >= OLED_HEIGHT / 8) return;

    uint16_t index = (ch - 32) * 10;

    for (uint8_t col = 0; col < 7; col++)
    {
        uint8_t col_data = 0;
        uint8_t col_data_next = 0;

        /* 前 8 行在当前页 */
        for (uint8_t row = 0; row < 8; row++)
        {
            if (OLED_Font7x10[index + row] & (0x40 >> col))
            {
                col_data |= (1 << row);
            }
        }

        /* 后 2 行在下一页 */
        for (uint8_t row = 0; row < 2; row++)
        {
            if (OLED_Font7x10[index + 8 + row] & (0x40 >> col))
            {
                col_data_next |= (1 << row);
            }
        }

        OLED_Buffer[OLED_CursorY * OLED_WIDTH + OLED_CursorX + col] = col_data;
        if (OLED_CursorY < OLED_HEIGHT / 8 - 1)
        {
            OLED_Buffer[(OLED_CursorY + 1) * OLED_WIDTH + OLED_CursorX + col] = col_data_next;
        }
    }

    OLED_CursorX += 7;
}

/**
  * @brief  在当前光标位置显示字符串
  */
void OLED_DisplayString(char *str)
{
    while (*str)
    {
        OLED_DisplayChar(*str);
        str++;
    }
    OLED_Update();
}
