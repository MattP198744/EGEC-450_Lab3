#ifndef LCD_H
#define LCD_H

#include "main.h"
#include <stdint.h>

void LCD_Init(void);
void LCD_Clear(void);
void LCD_OutCmd(uint8_t cmd);
void LCD_OutChar(char ch);
void LCD_Print(const char *str);
void LCD_OutString(char *pt);
void LCD_OutUDec(uint32_t n);
void LCD_OutUFix(uint32_t number);
void LCD_SetCursor(uint8_t col, uint8_t row);

#endif