#ifndef RS485_H
#define RS485_H

#include "stm32l4xx_hal.h"
#include <stdint.h>

#define RS485_DEVICE_COUNT 2U

typedef struct
{
    float power;
    float vswr;
    float temp;
    uint8_t online;
    uint8_t updated;
} RS485_DeviceData;

extern RS485_DeviceData rs485DeviceData[RS485_DEVICE_COUNT];

void RS485_Init(void);
void RS485_ProcessAll(void);

#endif /* RS485_H */
