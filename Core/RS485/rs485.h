#ifndef RS485_H
#define RS485_H

#include "stm32l4xx_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RS485_DEVICE_COUNT 4U

typedef struct
{
    uint8_t address;
    float frequency;
    float power;
    float vswr;
    float temperature;
    uint8_t online;
    uint32_t lastReceivedTick;
    uint8_t updated;
} RS485_AmplifierData;

void RS485_Init(void);
void processData(void);
void RS485_SafeTransmit(uint8_t *data, uint16_t size);
HAL_StatusTypeDef RS485_ReceiveToIdleBlocking(uint16_t *out_len);
void Smart_Process_Data(uint8_t *raw_data, uint16_t size);
void Process_Standard_Packet(uint8_t *packet);
uint8_t CharToHex(char character);
void Convert_ASCII_To_Bytes(uint8_t *ascii_in,
                            uint8_t *bytes_out,
                            uint16_t ascii_len);
uint8_t RS485_GetAmplifierData(uint8_t deviceIndex, RS485_AmplifierData *data);

#ifdef __cplusplus
}
#endif

#endif /* RS485_H */
