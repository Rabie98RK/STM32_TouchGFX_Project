/*
 * XPT2046.c
 *
 *  Created on: Jul 1, 2026
 *      Author: R.K
 */

#include "XPT2046.h"
#include <stdio.h>
#include <string.h>

#define CS_LOW()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET)
#define CS_HIGH()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET)
#define IRQ_READ() HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3)

// قراءة وهمية لتفعيل PENIRQ على XPT2046
void XPT2046_Init(void)
{
    CS_HIGH();
    HAL_Delay(10);
    uint8_t tx[3] = {0xD0, 0x00, 0x00};
    uint8_t rx[3] = {0};
    CS_LOW();
    HAL_SPI_TransmitReceive(&hspi1, tx, rx, 3, 10);
    CS_HIGH();
    HAL_Delay(5);
}

static uint16_t XPT2046_ReadRaw(uint8_t cmd)
{
    uint8_t tx[3] = {cmd, 0x00, 0x00};
    uint8_t rx[3] = {0};
    CS_LOW();
    HAL_SPI_TransmitReceive(&hspi1, tx, rx, 3, 10);
    CS_HIGH();
    return ((rx[1] << 8) | rx[2]) >> 3;
}

bool XPT2046_IsTouched(void)
{
    return (IRQ_READ() == GPIO_PIN_RESET);
}

bool XPT2046_GetCoords(int32_t *x, int32_t *y)
{
    uint16_t samples_x[4], samples_y[4];
    for (int i = 0; i < 4; i++) {
        samples_x[i] = XPT2046_ReadRaw(0xD0);
        samples_y[i] = XPT2046_ReadRaw(0x90);
    }

    // رتّب
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3 - i; j++) {
            if (samples_x[j] > samples_x[j+1]) {
                uint16_t t = samples_x[j]; samples_x[j] = samples_x[j+1]; samples_x[j+1] = t;
            }
            if (samples_y[j] > samples_y[j+1]) {
                uint16_t t = samples_y[j]; samples_y[j] = samples_y[j+1]; samples_y[j+1] = t;
            }
        }
    }

    // معدل الـ 2 الوسطى
    uint32_t raw_x = (samples_x[1] + samples_x[2]) / 2;
    uint32_t raw_y = (samples_y[1] + samples_y[2]) / 2;

    if (raw_x < 200 || raw_x > 3900) return false;
    if (raw_y < 200 || raw_y > 3900) return false;

    int32_t px = (int32_t)((raw_x - XPT2046_X_MIN) * SCREEN_WIDTH  / (XPT2046_X_MAX - XPT2046_X_MIN));
    int32_t py = (int32_t)((XPT2046_Y_MAX - raw_y) * SCREEN_HEIGHT / (XPT2046_Y_MAX - XPT2046_Y_MIN));

    if (px < 0) px = 0;
    if (px >= SCREEN_WIDTH)  px = SCREEN_WIDTH  - 1;
    if (py < 0) py = 0;
    if (py >= SCREEN_HEIGHT) py = SCREEN_HEIGHT - 1;

    *x = px;
    *y = py;
    return true;
}
