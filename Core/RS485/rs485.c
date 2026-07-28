#include "rs485.h"

#include "main.h"
#include "usart.h"

#include <string.h>

/* Sizes and timing copied from the proven ILI9488 implementation. */
#define Rx_Size                    (31U * 2U)
#define Tx_Size                    9U
#define RS485_RX_TO_IDLE_MS        200U
#define RS485_ONLINE_TIMEOUT_MS    10000U

static uint16_t Number_of_Bytes;
static uint8_t current_msg;
static const uint8_t total_msgs = 8U;

/* Exact approved query bytes, in the working code's status/VSWR order. */
static uint8_t amp_status_GPS[Tx_Size] = {0x7E, 0x08, 0x06, 0xDB, 0xFF, 0x00, 0x2E, 0xB3, 0x7F};
static uint8_t amp_VSWR_GPS[Tx_Size]   = {0x7E, 0x08, 0x06, 0x11, 0xFF, 0x00, 0x18, 0x52, 0x7F};
static uint8_t amp_status_H[Tx_Size]   = {0x7E, 0x08, 0x0B, 0xDB, 0xFF, 0x00, 0xA8, 0x8A, 0x7F};
static uint8_t amp_VSWR_H[Tx_Size]     = {0x7E, 0x08, 0x0B, 0x11, 0xFF, 0x00, 0x9E, 0x6B, 0x7F};
static uint8_t amp_status_L[Tx_Size]   = {0x7E, 0x08, 0x0A, 0xDB, 0xFF, 0x00, 0x1C, 0xFC, 0x7F};
static uint8_t amp_VSWR_L[Tx_Size]     = {0x7E, 0x08, 0x0A, 0x11, 0xFF, 0x00, 0x2A, 0x1D, 0x7F};
static uint8_t amp_status_D[Tx_Size]   = {0x7E, 0x08, 0x07, 0xDB, 0xFF, 0x00, 0x9A, 0xC5, 0x7F};
static uint8_t amp_VSWR_D[Tx_Size]     = {0x7E, 0x08, 0x07, 0x11, 0xFF, 0x00, 0xAC, 0x24, 0x7F};

static uint8_t *Par_messages[] =
{
    amp_status_GPS, amp_VSWR_GPS,
    amp_status_H,   amp_VSWR_H,
    amp_status_L,   amp_VSWR_L,
    amp_status_D,   amp_VSWR_D
};

static uint8_t rx_buffer[Rx_Size];
static RS485_AmplifierData amplifierData[RS485_DEVICE_COUNT];
static uint16_t packetSizeForValidation;

static int8_t rowFromPacketAddress(uint16_t address)
{
    if (address == 0x0806U) return 0;
    if (address == 0x080BU) return 1;
    if (address == 0x080AU) return 2;
    if (address == 0x0807U) return 3;
    return -1;
}

static void clearUartErrors(void)
{
    if (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_ORE) != RESET)
    {
        __HAL_UART_CLEAR_OREFLAG(&huart1);
    }
    if (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_FE) != RESET)
    {
        __HAL_UART_CLEAR_FEFLAG(&huart1);
    }
    if (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_NE) != RESET)
    {
        __HAL_UART_CLEAR_NEFLAG(&huart1);
    }
    huart1.ErrorCode = HAL_UART_ERROR_NONE;
}

static void updateOnlineTimeouts(void)
{
    uint8_t row;
    const uint32_t now = HAL_GetTick();

    for (row = 0U; row < RS485_DEVICE_COUNT; row++)
    {
        if ((amplifierData[row].online != 0U) &&
            ((uint32_t)(now - amplifierData[row].lastReceivedTick) > RS485_ONLINE_TIMEOUT_MS))
        {
            amplifierData[row].online = 0U;
            amplifierData[row].updated = 1U;
        }
    }
}

void RS485_Init(void)
{
    static const uint8_t addresses[RS485_DEVICE_COUNT] = {0x06U, 0x0BU, 0x0AU, 0x07U};
    uint8_t row;

    memset(rx_buffer, 0, sizeof(rx_buffer));
    memset(amplifierData, 0, sizeof(amplifierData));
    for (row = 0U; row < RS485_DEVICE_COUNT; row++)
    {
        amplifierData[row].address = addresses[row];
    }

    Number_of_Bytes = 0U;
    current_msg = 0U;
    packetSizeForValidation = 0U;
    HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);
    clearUartErrors();
}

void RS485_SafeTransmit(uint8_t *data, uint16_t size)
{
    /* Working sequence: transmit mode, blocking send, receive mode immediately. */
    HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_SET);
    (void)HAL_UART_Transmit(&huart1, data, size, 100U);
    HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);
}

HAL_StatusTypeDef RS485_ReceiveToIdleBlocking(uint16_t *out_len)
{
    clearUartErrors();
    *out_len = 0U;
    return HAL_UARTEx_ReceiveToIdle(&huart1,
                                    rx_buffer,
                                    Rx_Size,
                                    out_len,
                                    RS485_RX_TO_IDLE_MS);
}

uint8_t CharToHex(char character)
{
    if ((character >= '0') && (character <= '9')) return (uint8_t)(character - '0');
    if ((character >= 'A') && (character <= 'F')) return (uint8_t)(character - 'A' + 10);
    if ((character >= 'a') && (character <= 'f')) return (uint8_t)(character - 'a' + 10);
    return 0U;
}

void Convert_ASCII_To_Bytes(uint8_t *ascii_in, uint8_t *bytes_out, uint16_t ascii_len)
{
    uint16_t index;

    for (index = 0U; (uint16_t)(index + 1U) < ascii_len; index += 2U)
    {
        const uint8_t high = CharToHex((char)ascii_in[index]);
        const uint8_t low = CharToHex((char)ascii_in[index + 1U]);
        bytes_out[index / 2U] = (uint8_t)((high << 4) | low);
    }
}

void Smart_Process_Data(uint8_t *raw_data, uint16_t size)
{
    uint16_t index;

    if ((raw_data == NULL) || (size < 4U))
    {
        return;
    }

    for (index = 0U; index < (uint16_t)(size - 4U); index++)
    {
        if ((raw_data[index] == 0x7EU) ||
            ((raw_data[index] == (uint8_t)'7') &&
             ((uint16_t)(index + 1U) < size) &&
             (raw_data[index + 1U] == (uint8_t)'E')))
        {
            uint8_t final_packet[64] = {0};

            if (raw_data[index] == (uint8_t)'7')
            {
                uint16_t remaining_ascii = ((uint16_t)(size - index) > 60U)
                    ? 60U : (uint16_t)(size - index);
                remaining_ascii &= (uint16_t)~1U;
                Convert_ASCII_To_Bytes(&raw_data[index], final_packet, remaining_ascii);
                packetSizeForValidation = remaining_ascii / 2U;
            }
            else
            {
                const uint16_t remaining_bytes = ((uint16_t)(size - index) > 32U)
                    ? 32U : (uint16_t)(size - index);
                memcpy(final_packet, &raw_data[index], remaining_bytes);
                packetSizeForValidation = remaining_bytes;
            }

            Process_Standard_Packet(final_packet);
            break;
        }
    }
}

void Process_Standard_Packet(uint8_t *packet)
{
    int8_t row;
    uint8_t command;
    uint16_t address;

    if ((packet == NULL) || (packetSizeForValidation < 4U) || (packet[0] != 0x7EU))
    {
        return;
    }

    address = (uint16_t)(((uint16_t)packet[1] << 8) | packet[2]);
    row = rowFromPacketAddress(address);
    if (row < 0)
    {
        return;
    }

    command = packet[3];
    if ((command == 0xDBU) && (packetSizeForValidation >= 18U))
    {
        const uint16_t rawPower = (uint16_t)(((uint16_t)packet[7] << 8) | packet[6]);
        amplifierData[(uint8_t)row].power = (float)rawPower / 10.0f;
        amplifierData[(uint8_t)row].temperature = (float)packet[17];
    }
    else if ((command == 0x11U) && (packetSizeForValidation >= 20U))
    {
        amplifierData[(uint8_t)row].vswr = (float)packet[19] / 10.0f;
    }
    else
    {
        return;
    }

    amplifierData[(uint8_t)row].lastReceivedTick = HAL_GetTick();
    amplifierData[(uint8_t)row].online = 1U;
    amplifierData[(uint8_t)row].updated = 1U;
}

void processData(void)
{
    clearUartErrors();
    updateOnlineTimeouts();

    RS485_SafeTransmit(Par_messages[current_msg], Tx_Size);
    HAL_Delay(2U);
    Number_of_Bytes = 0U;

    if ((RS485_ReceiveToIdleBlocking(&Number_of_Bytes) == HAL_OK) &&
        (Number_of_Bytes > 0U))
    {
        HAL_GPIO_TogglePin(led_GPIO_Port, led_Pin);
        Smart_Process_Data(rx_buffer, Number_of_Bytes);
    }

    memset(rx_buffer, 0, sizeof(rx_buffer));
    HAL_Delay(50U);
    current_msg = (uint8_t)((current_msg + 1U) % total_msgs);
    updateOnlineTimeouts();
}

uint8_t RS485_GetAmplifierData(uint8_t deviceIndex, RS485_AmplifierData *data)
{
    if ((deviceIndex >= RS485_DEVICE_COUNT) || (data == NULL) ||
        (amplifierData[deviceIndex].updated == 0U))
    {
        return 0U;
    }

    *data = amplifierData[deviceIndex];
    amplifierData[deviceIndex].updated = 0U;
    return 1U;
}
