/*
 * XPT2046.h
 *
 *  Created on: Jul 1, 2026
 *      Author: R.K
 */

#ifndef XPT2046_H
#define XPT2046_H

#include "stm32l4xx_hal.h"
#include <stdbool.h>

#define XPT2046_X_MIN   330
#define XPT2046_X_MAX   3545
#define XPT2046_Y_MIN   400
#define XPT2046_Y_MAX   3527
#define SCREEN_WIDTH    800
#define SCREEN_HEIGHT   480

extern SPI_HandleTypeDef hspi1;
extern UART_HandleTypeDef huart1;

void  XPT2046_Init(void);
bool  XPT2046_IsTouched(void);
bool  XPT2046_GetCoords(int32_t *x, int32_t *y);

#endif
