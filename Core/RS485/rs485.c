#include "rs485.h"

#include "main.h"
#include "usart.h"

#include <string.h>

#define RS485_QUERY_SIZE       9U
#define RS485_RESPONSE_SIZE    64U
#define RS485_RECEIVE_TIMEOUT  200U
#define RS485_ONLINE_TIMEOUT   10000U

RS485_DeviceData rs485DeviceData[RS485_DEVICE_COUNT] = {0};

static const uint8_t queries[RS485_DEVICE_COUNT][2][RS485_QUERY_SIZE] =
{
    {
        {0x7E, 0x08, 0x0A, 0xDB, 0xFF, 0x00, 0x1C, 0xFC, 0x7F},
        {0x7E, 0x08, 0x0A, 0x11, 0xFF, 0x00, 0x2A, 0x1D, 0x7F}
    },
    {
        {0x7E, 0x08, 0x06, 0xDB, 0xFF, 0x00, 0x2E, 0xB3, 0x7F},
        {0x7E, 0x08, 0x06, 0x11, 0xFF, 0x00, 0x18, 0x52, 0x7F}
    }
};

static uint8_t responseBuffer[RS485_RESPONSE_SIZE];
static uint32_t lastStatusTick[RS485_DEVICE_COUNT] = {0};

static HAL_StatusTypeDef sendAndReceive(const uint8_t* query, uint16_t* receivedLength)
{
    memset(responseBuffer, 0, sizeof(responseBuffer));
    *receivedLength = 0;

    HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_SET);
    HAL_UART_Transmit(&huart1, (uint8_t*)query, RS485_QUERY_SIZE, 100);
    while (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_TC) == RESET)
    {
    }
    HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);

    HAL_Delay(2);
    return HAL_UARTEx_ReceiveToIdle(
        &huart1, responseBuffer, sizeof(responseBuffer), receivedLength, RS485_RECEIVE_TIMEOUT);
}

static void parseResponse(uint8_t deviceIndex, const uint8_t* packet)
{
    if (packet[0] != 0x7E)
    {
        return;
    }

    if (packet[3] == 0xDB)
    {
        const uint16_t rawPower = ((uint16_t)packet[7] << 8) | packet[6];
        rs485DeviceData[deviceIndex].power = rawPower / 10.0f;
        rs485DeviceData[deviceIndex].temp = (float)packet[17];
        lastStatusTick[deviceIndex] = HAL_GetTick();
        rs485DeviceData[deviceIndex].online = 1U;
        rs485DeviceData[deviceIndex].updated = 1U;
    }
    else if (packet[3] == 0x11)
    {
        rs485DeviceData[deviceIndex].vswr = (float)packet[19];
        rs485DeviceData[deviceIndex].updated = 1U;
    }
}

void RS485_Init(void)
{
}

void RS485_ProcessAll(void)
{
    for (uint8_t deviceIndex = 0; deviceIndex < RS485_DEVICE_COUNT; deviceIndex++)
    {
        uint16_t receivedLength = 0;

        if (sendAndReceive(queries[deviceIndex][0], &receivedLength) == HAL_OK && receivedLength > 0U)
        {
            parseResponse(deviceIndex, responseBuffer);
        }

        if (HAL_GetTick() - lastStatusTick[deviceIndex] > RS485_ONLINE_TIMEOUT)
        {
            rs485DeviceData[deviceIndex].online = 0U;
        }

        receivedLength = 0;
        if (sendAndReceive(queries[deviceIndex][1], &receivedLength) == HAL_OK && receivedLength > 0U)
        {
            parseResponse(deviceIndex, responseBuffer);
        }
    }
}
