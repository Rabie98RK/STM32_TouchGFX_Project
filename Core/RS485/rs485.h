#ifndef RS485_H
#define RS485_H

#include "stm32l4xx_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RS485_DEVICE_COUNT          4U
#define RS485_SETTINGS_NO_DEVICE    0xFFU
#define RS485_ATT_MIN_VALUE         1U
#define RS485_ATT_MAX_VALUE         30U
#define RS485_ATT_STEP_VALUE        1U

typedef struct
{
    uint8_t address;

    float frequency;
    float power;
    float vswr;
    float temperature;

    uint8_t online;

    /* Last confirmed ON/OFF state from a valid command 0x11 response. */
    uint8_t powerOn;

    /* 1 only while powerOn is confirmed by a valid command 0x11 response. */
    uint8_t powerStateValid;

    /* Last confirmed integer ATT value decoded from command 0x11. */
    uint8_t attValue;

    /* 1 only after a valid ATT field has been decoded. */
    uint8_t attValid;

    /* 1 only when exact approved ON/OFF command frames exist for this device. */
    uint8_t controlAvailable;

    /* Shared RS485 control/startup/settings transaction busy indication. */
    uint8_t controlBusy;

    uint32_t lastReceivedTick;
    uint8_t updated;
} RS485_AmplifierData;

typedef enum
{
    RS485_SETTINGS_STATUS_SELECT_AMPLIFIER = 0,
    RS485_SETTINGS_STATUS_READING,
    RS485_SETTINGS_STATUS_READY,
    RS485_SETTINGS_STATUS_SETTING,
    RS485_SETTINGS_STATUS_SET_SUCCESS,
    RS485_SETTINGS_STATUS_NO_RESPONSE
} RS485_SettingsStatus;

typedef struct
{
    uint8_t selectedDevice;
    uint8_t busy;
    uint8_t attValid;
    uint8_t powerValid;
    uint8_t attValue;
    float power;
    uint8_t status;
    uint8_t updated;
} RS485_SettingsData;

void RS485_Init(void);
void processData(void);
void RS485_SafeTransmit(const uint8_t *data, uint16_t size);
HAL_StatusTypeDef RS485_ReceiveToIdleBlocking(uint16_t *out_len);
void Smart_Process_Data(uint8_t *raw_data, uint16_t size);
void Process_Standard_Packet(uint8_t *packet);
uint8_t CharToHex(char character);
void Convert_ASCII_To_Bytes(uint8_t *ascii_in,
                            uint8_t *bytes_out,
                            uint16_t ascii_len);
uint8_t RS485_GetAmplifierData(uint8_t deviceIndex, RS485_AmplifierData *data);

/* Stores one bounded, serialized ON/OFF request. It never transmits directly. */
uint8_t RS485_RequestPowerState(uint8_t deviceIndex, uint8_t desiredOn);

/* Settings-screen mode. Normal page polling is suspended while this mode is active. */
uint8_t RS485_EnterSettingsMode(void);
uint8_t RS485_ExitSettingsMode(void);
uint8_t RS485_SettingsSelectDevice(uint8_t deviceIndex);
uint8_t RS485_SettingsRequestAtt(uint8_t deviceIndex, uint8_t attValue);
uint8_t RS485_GetSettingsData(RS485_SettingsData *data);

#ifdef __cplusplus
}
#endif

#endif /* RS485_H */
