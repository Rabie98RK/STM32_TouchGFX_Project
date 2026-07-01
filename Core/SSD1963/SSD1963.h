/*
 * SSD1963.h
 *
 *  Created on: Jun 17, 2026
 *      Author: R.K
 */

#ifndef SSD1963_H_
#define SSD1963_H_

#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

// أهم خطوة: تعريف أبعاد الشاشة ليتعرف عليها ملف الـ .c
#define SSD1963_WIDTH   800
#define SSD1963_HEIGHT  480

// التصريحات عن الدوال القياسية للاختبار
void SSD1963_Init(void);
void SSD1963_WriteCommand(uint16_t cmd);
void SSD1963_WriteData(uint16_t data);
void SSD1963_SetAddressWindow(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void SSD1963_Clear(uint16_t color);
void SSD1963_DrawRect(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color);
void SSD1963_WriteDataStream(uint16_t* buffer, uint32_t count);

#endif /* SSD1963_H_ */
