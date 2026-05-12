#include "LCD.h"
#include "stm32f0xx_hal.h"
#include "main.h"
#include <stdio.h>

#define LCD_D4_PORT GPIOA
#define LCD_D5_PORT GPIOA
#define LCD_D6_PORT GPIOA
#define LCD_D7_PORT GPIOA
#define LCD_RS_PORT GPIOB
#define LCD_EN_PORT GPIOB
#define LCD_D4_PIN GPIO_PIN_4
#define LCD_D5_PIN GPIO_PIN_5
#define LCD_D6_PIN GPIO_PIN_6
#define LCD_D7_PIN GPIO_PIN_7
#define LCD_RS_PIN GPIO_PIN_11
#define LCD_EN_PIN GPIO_PIN_12

static void LCD_PulseEnable(void) {
    HAL_GPIO_WritePin(LCD_EN_PORT, LCD_EN_PIN, GPIO_PIN_SET);
    HAL_Delay(2);
    HAL_GPIO_WritePin(LCD_EN_PORT, LCD_EN_PIN, GPIO_PIN_RESET);
    HAL_Delay(2);
}

static void LCD_Send4Bits(uint8_t data) {
    HAL_GPIO_WritePin(LCD_D4_PORT, LCD_D4_PIN, (data & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_D5_PORT, LCD_D5_PIN, (data & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_D6_PORT, LCD_D6_PIN, (data & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_D7_PORT, LCD_D7_PIN, (data & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    LCD_PulseEnable();
}

static void LCD_Send(uint8_t data, uint8_t rs) {
    HAL_GPIO_WritePin(LCD_RS_PORT, LCD_RS_PIN, rs ? GPIO_PIN_SET : GPIO_PIN_RESET);
    LCD_Send4Bits(data >> 4);
    LCD_Send4Bits(data & 0x0F);
    HAL_Delay(2);
}

void LCD_Init(void) {
    HAL_Delay(50);
    
    LCD_Send4Bits(0x03);
    HAL_Delay(5);
    LCD_Send4Bits(0x03);
    HAL_Delay(5);
    LCD_Send4Bits(0x03);
    HAL_Delay(5);
    LCD_Send4Bits(0x02);
    HAL_Delay(5);

    LCD_Send(0x28, 0);
    HAL_Delay(5);
    LCD_Send(0x0C, 0);
    HAL_Delay(5);
    LCD_Send(0x06, 0);
    HAL_Delay(5);
    LCD_Send(0x01, 0);
    HAL_Delay(5);
}

void LCD_Clear(void) {
    LCD_Send(0x01, 0);
    HAL_Delay(2);
}

void LCD_OutCmd(uint8_t cmd) {
    LCD_Send(cmd, 0);
}

void LCD_OutChar(char ch) {
    LCD_Send(ch, 1);
}

void LCD_Print(const char *str) {
    while (*str) LCD_OutChar(*str++);
}

void LCD_SetCursor(uint8_t col, uint8_t row) {
    uint8_t addr = (row == 0) ? col : 0x40 + col;
    LCD_Send(0x80 | addr, 0);
}

void LCD_OutString(char *pt) {
    while (*pt) {
        LCD_OutChar(*pt++);
    }
}

void LCD_OutUDec(uint32_t n) {
    char buf[11];
    sprintf(buf, "%u", n);
    LCD_OutString(buf);
}

void LCD_OutUFix(uint32_t number) {
    char buf[8];
    if (number > 9999) {
        LCD_OutString("*.***");
    } else {
        sprintf(buf, "%u.%03u", number / 1000, number % 1000);
        LCD_OutString(buf);
    }
}