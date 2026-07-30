#include "rs485.h"

#include "main.h"
#include "usart.h"

#include <string.h>

/* Sizes and timing copied from the proven implementation. */
#define Rx_Size                              (31U * 2U)
#define Tx_Size                              9U
#define RS485_RX_TO_IDLE_MS                  200U
#define RS485_ONLINE_TIMEOUT_MS              10000U
#define RS485_STARTUP_STATUS_MAX_ATTEMPTS    3U
#define RS485_CONTROL_MAX_ATTEMPTS           3U
#define RS485_SETTINGS_MAX_ATTEMPTS          3U
#define RS485_ATT_SET_FRAME_MAX_SIZE         20U
#define RS485_DECODED_FRAME_MAX_SIZE         64U

/* Exact approved query bytes, in the working code's status/VSWR order. */
static const uint8_t amp_status_GPS[Tx_Size] = {0x7E, 0x08, 0x06, 0xDB, 0xFF, 0x00, 0x2E, 0xB3, 0x7F};
static const uint8_t amp_VSWR_GPS[Tx_Size]   = {0x7E, 0x08, 0x06, 0x11, 0xFF, 0x00, 0x18, 0x52, 0x7F};
static const uint8_t amp_status_H[Tx_Size]   = {0x7E, 0x08, 0x0B, 0xDB, 0xFF, 0x00, 0xA8, 0x8A, 0x7F};
static const uint8_t amp_VSWR_H[Tx_Size]     = {0x7E, 0x08, 0x0B, 0x11, 0xFF, 0x00, 0x9E, 0x6B, 0x7F};
static const uint8_t amp_status_L[Tx_Size]   = {0x7E, 0x08, 0x0A, 0xDB, 0xFF, 0x00, 0x1C, 0xFC, 0x7F};
static const uint8_t amp_VSWR_L[Tx_Size]     = {0x7E, 0x08, 0x0A, 0x11, 0xFF, 0x00, 0x2A, 0x1D, 0x7F};
static const uint8_t amp_status_D[Tx_Size]   = {0x7E, 0x08, 0x07, 0xDB, 0xFF, 0x00, 0x9A, 0xC5, 0x7F};
static const uint8_t amp_VSWR_D[Tx_Size]     = {0x7E, 0x08, 0x07, 0x11, 0xFF, 0x00, 0xAC, 0x24, 0x7F};

/* Exact approved WIFI.L ON/OFF control frames. */
static const uint8_t wifiLPowerOffFrame[] =
{
    0x7E, 0x08, 0x0A, 0x22, 0xFF, 0x01, 0x00, 0x98, 0x6D, 0x7F
};

static const uint8_t wifiLPowerOnFrame[] =
{
    0x7E, 0x08, 0x0A, 0x22, 0xFF, 0x01, 0x01, 0xB9, 0x7D, 0x82, 0x7F
};

static const uint8_t wifiLPowerOffAck[] =
{
    0x7E, 0x08, 0x0A, 0x22, 0x00, 0x01, 0x00, 0xFB, 0xA2, 0x7F
};

static const uint8_t wifiLPowerOnAck[] =
{
    0x7E, 0x08, 0x0A, 0x22, 0x00, 0x01, 0x01, 0xDA, 0xB2, 0x7F
};

static const uint8_t *const Par_messages[] =
{
    amp_status_GPS, amp_VSWR_GPS,
    amp_status_H,   amp_VSWR_H,
    amp_status_L,   amp_VSWR_L,
    amp_status_D,   amp_VSWR_D
};

static const uint8_t *const statusQueryMessages[RS485_DEVICE_COUNT] =
{
    amp_VSWR_GPS,
    amp_VSWR_H,
    amp_VSWR_L,
    amp_VSWR_D
};

static const uint8_t *const powerQueryMessages[RS485_DEVICE_COUNT] =
{
    amp_status_GPS,
    amp_status_H,
    amp_status_L,
    amp_status_D
};

typedef struct
{
    const uint8_t *onFrame;
    uint16_t onFrameLength;
    const uint8_t *onAck;
    uint16_t onAckLength;
    const uint8_t *offFrame;
    uint16_t offFrameLength;
    const uint8_t *offAck;
    uint16_t offAckLength;
    uint8_t controlAvailable;
} RS485_ControlConfig;

/* Add future approved ON/OFF frames only in this table. */
static const RS485_ControlConfig controlConfig[RS485_DEVICE_COUNT] =
{
    {NULL, 0U, NULL, 0U, NULL, 0U, NULL, 0U, 0U},
    {NULL, 0U, NULL, 0U, NULL, 0U, NULL, 0U, 0U},
    {
        wifiLPowerOnFrame,  (uint16_t)sizeof(wifiLPowerOnFrame),
        wifiLPowerOnAck,    (uint16_t)sizeof(wifiLPowerOnAck),
        wifiLPowerOffFrame, (uint16_t)sizeof(wifiLPowerOffFrame),
        wifiLPowerOffAck,   (uint16_t)sizeof(wifiLPowerOffAck),
        1U
    },
    {NULL, 0U, NULL, 0U, NULL, 0U, NULL, 0U, 0U}
};

typedef enum
{
    RS485_MODE_NORMAL = 0,
    RS485_MODE_SETTINGS
} RS485_CommunicationMode;

typedef enum
{
    RS485_CONTROL_IDLE = 0,
    RS485_CONTROL_SEND_COMMAND,
    RS485_CONTROL_VERIFY_STATUS
} RS485_ControlPhase;

typedef enum
{
    RS485_SETTINGS_PHASE_IDLE = 0,
    RS485_SETTINGS_PHASE_READ_ATT,
    RS485_SETTINGS_PHASE_READ_POWER,
    RS485_SETTINGS_PHASE_SEND_ATT,
    RS485_SETTINGS_PHASE_VERIFY_ATT
} RS485_SettingsPhase;

static uint16_t Number_of_Bytes;
static uint8_t current_msg;
static const uint8_t total_msgs = 8U;
static uint8_t rx_buffer[Rx_Size];
static RS485_AmplifierData amplifierData[RS485_DEVICE_COUNT];
static uint16_t packetSizeForValidation;
static uint32_t statusResponseCounter[RS485_DEVICE_COUNT];
static uint32_t attResponseCounter[RS485_DEVICE_COUNT];
static uint32_t powerResponseCounter[RS485_DEVICE_COUNT];

static uint8_t startupScanActive;
static uint8_t startupDeviceIndex;
static uint8_t startupAttemptCount;

static RS485_ControlPhase controlPhase;
static uint8_t controlDeviceIndex;
static uint8_t controlDesiredOn;
static uint8_t controlAttemptCount;
static uint8_t controlSawValidCommunication;

static RS485_CommunicationMode communicationMode;
static RS485_SettingsPhase settingsPhase;
static RS485_SettingsData settingsData;
static uint8_t settingsAttemptCount;
static uint8_t settingsRequestedAtt;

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

static void setAllControlBusy(uint8_t busy)
{
    uint8_t row;

    for (row = 0U; row < RS485_DEVICE_COUNT; row++)
    {
        amplifierData[row].controlBusy = busy;
        amplifierData[row].updated = 1U;
    }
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
            amplifierData[row].powerStateValid = 0U;
            amplifierData[row].updated = 1U;
        }
    }
}

static uint8_t exchangeFrame(const uint8_t *frame, uint16_t frameLength)
{
    clearUartErrors();
    RS485_SafeTransmit(frame, frameLength);
    HAL_Delay(2U);
    Number_of_Bytes = 0U;

    if ((RS485_ReceiveToIdleBlocking(&Number_of_Bytes) == HAL_OK) &&
        (Number_of_Bytes > 0U))
    {
        HAL_GPIO_TogglePin(led_GPIO_Port, led_Pin);
        return 1U;
    }

    return 0U;
}

static void finishExchange(void)
{
    memset(rx_buffer, 0, sizeof(rx_buffer));
    HAL_Delay(50U);
    updateOnlineTimeouts();
}

static uint16_t crc16Xmodem(const uint8_t *data, uint16_t length)
{
    uint16_t crc = 0U;
    uint16_t index;

    for (index = 0U; index < length; index++)
    {
        uint8_t bit;
        crc ^= (uint16_t)((uint16_t)data[index] << 8);

        for (bit = 0U; bit < 8U; bit++)
        {
            if ((crc & 0x8000U) != 0U)
            {
                crc = (uint16_t)((crc << 1) ^ 0x1021U);
            }
            else
            {
                crc = (uint16_t)(crc << 1);
            }
        }
    }

    return crc;
}

static uint8_t decodedFrameIsValid(const uint8_t *frame, uint16_t frameLength)
{
    uint16_t expectedLength;
    uint16_t calculatedCrc;
    uint16_t receivedCrc;

    if ((frame == NULL) || (frameLength < 9U) ||
        (frame[0] != 0x7EU) || (frame[frameLength - 1U] != 0x7FU))
    {
        return 0U;
    }

    expectedLength = (uint16_t)(9U + frame[5]);
    if (frameLength != expectedLength)
    {
        return 0U;
    }

    calculatedCrc = crc16Xmodem(&frame[1], (uint16_t)(frameLength - 4U));
    receivedCrc = (uint16_t)((uint16_t)frame[frameLength - 3U] |
                             ((uint16_t)frame[frameLength - 2U] << 8));

    return (calculatedCrc == receivedCrc) ? 1U : 0U;
}

/* Reserved bytes are escaped as 0x7D followed by (byte XOR 0xFF). */
static uint16_t decodeWireFrame(const uint8_t *wire,
                                uint16_t wireLength,
                                uint16_t startIndex,
                                uint8_t *decoded,
                                uint16_t decodedCapacity)
{
    uint16_t inputIndex;
    uint16_t outputLength = 0U;

    if ((wire == NULL) || (decoded == NULL) ||
        (startIndex >= wireLength) || (wire[startIndex] != 0x7EU) ||
        (decodedCapacity < 2U))
    {
        return 0U;
    }

    decoded[outputLength++] = 0x7EU;

    for (inputIndex = (uint16_t)(startIndex + 1U);
         inputIndex < wireLength;
         inputIndex++)
    {
        uint8_t value = wire[inputIndex];

        if (value == 0x7FU)
        {
            if (outputLength >= decodedCapacity)
            {
                return 0U;
            }
            decoded[outputLength++] = 0x7FU;
            return outputLength;
        }

        if (value == 0x7DU)
        {
            if ((uint16_t)(inputIndex + 1U) >= wireLength)
            {
                return 0U;
            }
            inputIndex++;
            value = (uint8_t)(wire[inputIndex] ^ 0xFFU);
        }

        if (outputLength >= decodedCapacity)
        {
            return 0U;
        }
        decoded[outputLength++] = value;
    }

    return 0U;
}

static uint16_t decodeFirstReceivedFrame(uint8_t *decoded, uint16_t decodedCapacity)
{
    uint16_t index;

    for (index = 0U; index < Number_of_Bytes; index++)
    {
        if (rx_buffer[index] == 0x7EU)
        {
            return decodeWireFrame(rx_buffer,
                                   Number_of_Bytes,
                                   index,
                                   decoded,
                                   decodedCapacity);
        }
    }

    return 0U;
}

static uint8_t receivedContainsExactFrame(const uint8_t *expected,
                                          uint16_t expectedLength)
{
    uint16_t offset;

    if ((expected == NULL) || (expectedLength == 0U) ||
        (Number_of_Bytes < expectedLength))
    {
        return 0U;
    }

    for (offset = 0U;
         offset <= (uint16_t)(Number_of_Bytes - expectedLength);
         offset++)
    {
        if (memcmp(&rx_buffer[offset], expected, expectedLength) == 0)
        {
            return 1U;
        }
    }

    return 0U;
}

static uint8_t appendEscapedByte(uint8_t value,
                                 uint8_t *frame,
                                 uint16_t frameCapacity,
                                 uint16_t *frameLength)
{
    if ((frame == NULL) || (frameLength == NULL))
    {
        return 0U;
    }

    if ((value == 0x7DU) || (value == 0x7EU) || (value == 0x7FU))
    {
        if ((uint16_t)(*frameLength + 2U) > frameCapacity)
        {
            return 0U;
        }
        frame[(*frameLength)++] = 0x7DU;
        frame[(*frameLength)++] = (uint8_t)(value ^ 0xFFU);
    }
    else
    {
        if ((uint16_t)(*frameLength + 1U) > frameCapacity)
        {
            return 0U;
        }
        frame[(*frameLength)++] = value;
    }

    return 1U;
}

static uint16_t buildAttSetFrame(uint8_t deviceIndex,
                                 uint8_t attValue,
                                 uint8_t *frame,
                                 uint16_t frameCapacity)
{
    uint8_t body[6];
    uint16_t crc;
    uint16_t frameLength = 0U;
    uint8_t index;

    if ((deviceIndex >= RS485_DEVICE_COUNT) ||
        (attValue < RS485_ATT_MIN_VALUE) ||
        (attValue > RS485_ATT_MAX_VALUE) ||
        (frame == NULL) || (frameCapacity < 10U))
    {
        return 0U;
    }

    body[0] = 0x08U;
    body[1] = amplifierData[deviceIndex].address;
    body[2] = 0x24U;
    body[3] = 0xFFU;
    body[4] = 0x01U;
    body[5] = (uint8_t)(attValue * 2U);
    crc = crc16Xmodem(body, (uint16_t)sizeof(body));

    frame[frameLength++] = 0x7EU;

    for (index = 0U; index < (uint8_t)sizeof(body); index++)
    {
        if (appendEscapedByte(body[index], frame, frameCapacity, &frameLength) == 0U)
        {
            return 0U;
        }
    }

    if ((appendEscapedByte((uint8_t)(crc & 0xFFU),
                           frame, frameCapacity, &frameLength) == 0U) ||
        (appendEscapedByte((uint8_t)(crc >> 8),
                           frame, frameCapacity, &frameLength) == 0U) ||
        ((uint16_t)(frameLength + 1U) > frameCapacity))
    {
        return 0U;
    }

    frame[frameLength++] = 0x7FU;
    return frameLength;
}

static uint8_t receivedAttSetAckIsValid(uint8_t deviceIndex, uint8_t attValue)
{
    uint8_t decoded[RS485_DECODED_FRAME_MAX_SIZE];
    const uint16_t decodedLength = decodeFirstReceivedFrame(decoded,
                                                            (uint16_t)sizeof(decoded));

    if ((deviceIndex >= RS485_DEVICE_COUNT) ||
        (decodedFrameIsValid(decoded, decodedLength) == 0U) ||
        (decodedLength != 10U))
    {
        return 0U;
    }

    return ((decoded[1] == 0x08U) &&
            (decoded[2] == amplifierData[deviceIndex].address) &&
            (decoded[3] == 0x24U) &&
            (decoded[4] == 0x00U) &&
            (decoded[5] == 0x01U) &&
            (decoded[6] == attValue)) ? 1U : 0U;
}

static void completeStartupDevice(void)
{
    startupAttemptCount = 0U;
    startupDeviceIndex++;

    if (startupDeviceIndex >= RS485_DEVICE_COUNT)
    {
        startupScanActive = 0U;
        setAllControlBusy(0U);
    }
}

static void processStartupScan(void)
{
    const uint8_t deviceIndex = startupDeviceIndex;
    const uint32_t responseCounterBefore = statusResponseCounter[deviceIndex];

    if (exchangeFrame(statusQueryMessages[deviceIndex], Tx_Size) != 0U)
    {
        Smart_Process_Data(rx_buffer, Number_of_Bytes);
    }

    if ((statusResponseCounter[deviceIndex] != responseCounterBefore) &&
        (amplifierData[deviceIndex].powerStateValid != 0U))
    {
        completeStartupDevice();
    }
    else
    {
        startupAttemptCount++;
        if (startupAttemptCount >= RS485_STARTUP_STATUS_MAX_ATTEMPTS)
        {
            amplifierData[deviceIndex].online = 0U;
            amplifierData[deviceIndex].powerStateValid = 0U;
            amplifierData[deviceIndex].updated = 1U;
            completeStartupDevice();
        }
    }

    finishExchange();
}

static void finishControlTransaction(uint8_t success)
{
    if ((success == 0U) && (controlSawValidCommunication == 0U))
    {
        amplifierData[controlDeviceIndex].online = 0U;
        amplifierData[controlDeviceIndex].powerStateValid = 0U;
        amplifierData[controlDeviceIndex].updated = 1U;
    }

    controlPhase = RS485_CONTROL_IDLE;
    controlAttemptCount = 0U;
    controlSawValidCommunication = 0U;
    setAllControlBusy(0U);
}

static void failCurrentControlAttempt(void)
{
    controlAttemptCount++;

    if (controlAttemptCount >= RS485_CONTROL_MAX_ATTEMPTS)
    {
        finishControlTransaction(0U);
    }
    else
    {
        controlPhase = RS485_CONTROL_SEND_COMMAND;
    }
}

static void processControlTransaction(void)
{
    const RS485_ControlConfig *config = &controlConfig[controlDeviceIndex];

    if (controlPhase == RS485_CONTROL_SEND_COMMAND)
    {
        const uint8_t *frame = controlDesiredOn != 0U
            ? config->onFrame : config->offFrame;
        const uint16_t frameLength = controlDesiredOn != 0U
            ? config->onFrameLength : config->offFrameLength;
        const uint8_t *expectedAck = controlDesiredOn != 0U
            ? config->onAck : config->offAck;
        const uint16_t expectedAckLength = controlDesiredOn != 0U
            ? config->onAckLength : config->offAckLength;

        if ((exchangeFrame(frame, frameLength) != 0U) &&
            (receivedContainsExactFrame(expectedAck, expectedAckLength) != 0U))
        {
            amplifierData[controlDeviceIndex].online = 1U;
            amplifierData[controlDeviceIndex].lastReceivedTick = HAL_GetTick();
            amplifierData[controlDeviceIndex].updated = 1U;
            controlSawValidCommunication = 1U;
            controlPhase = RS485_CONTROL_VERIFY_STATUS;
        }
        else
        {
            failCurrentControlAttempt();
        }

        finishExchange();
        return;
    }

    if (controlPhase == RS485_CONTROL_VERIFY_STATUS)
    {
        const uint32_t responseCounterBefore = statusResponseCounter[controlDeviceIndex];

        if (exchangeFrame(statusQueryMessages[controlDeviceIndex], Tx_Size) != 0U)
        {
            Smart_Process_Data(rx_buffer, Number_of_Bytes);
        }

        if (statusResponseCounter[controlDeviceIndex] != responseCounterBefore)
        {
            controlSawValidCommunication = 1U;

            if ((amplifierData[controlDeviceIndex].powerStateValid != 0U) &&
                (amplifierData[controlDeviceIndex].powerOn == controlDesiredOn))
            {
                finishControlTransaction(1U);
            }
            else
            {
                failCurrentControlAttempt();
            }
        }
        else
        {
            failCurrentControlAttempt();
        }

        finishExchange();
    }
}

static void markSettingsUpdated(void)
{
    settingsData.updated = 1U;
}

static void finishSettingsOperation(uint8_t status)
{
    settingsPhase = RS485_SETTINGS_PHASE_IDLE;
    settingsAttemptCount = 0U;
    settingsData.busy = 0U;
    settingsData.status = status;
    markSettingsUpdated();
}

static void failSettingsAttempt(RS485_SettingsPhase retryPhase)
{
    settingsAttemptCount++;

    if (settingsAttemptCount >= RS485_SETTINGS_MAX_ATTEMPTS)
    {
        finishSettingsOperation((uint8_t)RS485_SETTINGS_STATUS_NO_RESPONSE);
    }
    else
    {
        settingsPhase = retryPhase;
    }
}

static void processSettingsMode(void)
{
    const uint8_t deviceIndex = settingsData.selectedDevice;

    if ((settingsPhase == RS485_SETTINGS_PHASE_IDLE) ||
        (deviceIndex >= RS485_DEVICE_COUNT))
    {
        return;
    }

    if (settingsPhase == RS485_SETTINGS_PHASE_READ_ATT)
    {
        const uint32_t counterBefore = attResponseCounter[deviceIndex];

        if (exchangeFrame(statusQueryMessages[deviceIndex], Tx_Size) != 0U)
        {
            Smart_Process_Data(rx_buffer, Number_of_Bytes);
        }

        if ((attResponseCounter[deviceIndex] != counterBefore) &&
            (amplifierData[deviceIndex].attValid != 0U))
        {
            settingsData.attValue = amplifierData[deviceIndex].attValue;
            settingsData.attValid = 1U;
            settingsAttemptCount = 0U;
            settingsPhase = RS485_SETTINGS_PHASE_READ_POWER;
            markSettingsUpdated();
        }
        else
        {
            failSettingsAttempt(RS485_SETTINGS_PHASE_READ_ATT);
        }

        finishExchange();
        return;
    }

    if (settingsPhase == RS485_SETTINGS_PHASE_READ_POWER)
    {
        const uint32_t counterBefore = powerResponseCounter[deviceIndex];

        if (exchangeFrame(powerQueryMessages[deviceIndex], Tx_Size) != 0U)
        {
            Smart_Process_Data(rx_buffer, Number_of_Bytes);
        }

        if (powerResponseCounter[deviceIndex] != counterBefore)
        {
            settingsData.power = amplifierData[deviceIndex].power;
            settingsData.powerValid = 1U;
            finishSettingsOperation((uint8_t)RS485_SETTINGS_STATUS_READY);
        }
        else
        {
            failSettingsAttempt(RS485_SETTINGS_PHASE_READ_POWER);
        }

        finishExchange();
        return;
    }

    if (settingsPhase == RS485_SETTINGS_PHASE_SEND_ATT)
    {
        uint8_t frame[RS485_ATT_SET_FRAME_MAX_SIZE];
        const uint16_t frameLength = buildAttSetFrame(deviceIndex,
                                                      settingsRequestedAtt,
                                                      frame,
                                                      (uint16_t)sizeof(frame));

        if ((frameLength != 0U) &&
            (exchangeFrame(frame, frameLength) != 0U) &&
            (receivedAttSetAckIsValid(deviceIndex, settingsRequestedAtt) != 0U))
        {
            amplifierData[deviceIndex].online = 1U;
            amplifierData[deviceIndex].lastReceivedTick = HAL_GetTick();
            amplifierData[deviceIndex].updated = 1U;
            settingsPhase = RS485_SETTINGS_PHASE_VERIFY_ATT;
        }
        else
        {
            failSettingsAttempt(RS485_SETTINGS_PHASE_SEND_ATT);
        }

        finishExchange();
        return;
    }

    if (settingsPhase == RS485_SETTINGS_PHASE_VERIFY_ATT)
    {
        const uint32_t counterBefore = attResponseCounter[deviceIndex];

        if (exchangeFrame(statusQueryMessages[deviceIndex], Tx_Size) != 0U)
        {
            Smart_Process_Data(rx_buffer, Number_of_Bytes);
        }

        if ((attResponseCounter[deviceIndex] != counterBefore) &&
            (amplifierData[deviceIndex].attValid != 0U) &&
            (amplifierData[deviceIndex].attValue == settingsRequestedAtt))
        {
            settingsData.attValue = amplifierData[deviceIndex].attValue;
            settingsData.attValid = 1U;
            finishSettingsOperation((uint8_t)RS485_SETTINGS_STATUS_SET_SUCCESS);
        }
        else
        {
            failSettingsAttempt(RS485_SETTINGS_PHASE_SEND_ATT);
        }

        finishExchange();
    }
}

void RS485_Init(void)
{
    static const uint8_t addresses[RS485_DEVICE_COUNT] = {0x06U, 0x0BU, 0x0AU, 0x07U};
    uint8_t row;

    memset(rx_buffer, 0, sizeof(rx_buffer));
    memset(amplifierData, 0, sizeof(amplifierData));
    memset(statusResponseCounter, 0, sizeof(statusResponseCounter));
    memset(attResponseCounter, 0, sizeof(attResponseCounter));
    memset(powerResponseCounter, 0, sizeof(powerResponseCounter));
    memset(&settingsData, 0, sizeof(settingsData));

    for (row = 0U; row < RS485_DEVICE_COUNT; row++)
    {
        amplifierData[row].address = addresses[row];
        amplifierData[row].online = 0U;
        amplifierData[row].powerOn = 0U;
        amplifierData[row].powerStateValid = 0U;
        amplifierData[row].attValue = RS485_ATT_MIN_VALUE;
        amplifierData[row].attValid = 0U;
        amplifierData[row].controlAvailable = controlConfig[row].controlAvailable;

        /* Keep every ON/OFF control disabled until the complete startup scan ends. */
        amplifierData[row].controlBusy = 1U;
        amplifierData[row].updated = 1U;
    }

    Number_of_Bytes = 0U;
    current_msg = 0U;
    packetSizeForValidation = 0U;

    startupScanActive = 1U;
    startupDeviceIndex = 0U;
    startupAttemptCount = 0U;

    controlPhase = RS485_CONTROL_IDLE;
    controlDeviceIndex = 0U;
    controlDesiredOn = 0U;
    controlAttemptCount = 0U;
    controlSawValidCommunication = 0U;

    communicationMode = RS485_MODE_NORMAL;
    settingsPhase = RS485_SETTINGS_PHASE_IDLE;
    settingsAttemptCount = 0U;
    settingsRequestedAtt = RS485_ATT_MIN_VALUE;
    settingsData.selectedDevice = RS485_SETTINGS_NO_DEVICE;
    settingsData.status = (uint8_t)RS485_SETTINGS_STATUS_SELECT_AMPLIFIER;
    settingsData.updated = 1U;

    HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);
    clearUartErrors();
}

void RS485_SafeTransmit(const uint8_t *data, uint16_t size)
{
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

    for (index = 0U; index < size; index++)
    {
        uint8_t decoded[RS485_DECODED_FRAME_MAX_SIZE] = {0};
        uint16_t decodedLength = 0U;

        if (raw_data[index] == 0x7EU)
        {
            decodedLength = decodeWireFrame(raw_data,
                                            size,
                                            index,
                                            decoded,
                                            (uint16_t)sizeof(decoded));
        }
        else if ((raw_data[index] == (uint8_t)'7') &&
                 ((uint16_t)(index + 1U) < size) &&
                 ((raw_data[index + 1U] == (uint8_t)'E') ||
                  (raw_data[index + 1U] == (uint8_t)'e')))
        {
            uint8_t wireBytes[RS485_DECODED_FRAME_MAX_SIZE] = {0};
            uint16_t asciiEnd = index;
            uint16_t asciiLength;

            while ((uint16_t)(asciiEnd + 1U) < size)
            {
                if ((raw_data[asciiEnd] == (uint8_t)'7') &&
                    ((raw_data[asciiEnd + 1U] == (uint8_t)'F') ||
                     (raw_data[asciiEnd + 1U] == (uint8_t)'f')))
                {
                    asciiEnd = (uint16_t)(asciiEnd + 2U);
                    break;
                }
                asciiEnd = (uint16_t)(asciiEnd + 2U);
            }

            asciiLength = (uint16_t)(asciiEnd - index);
            if (asciiLength > (uint16_t)(sizeof(wireBytes) * 2U))
            {
                asciiLength = (uint16_t)(sizeof(wireBytes) * 2U);
            }
            asciiLength &= (uint16_t)~1U;

            Convert_ASCII_To_Bytes(&raw_data[index], wireBytes, asciiLength);
            decodedLength = decodeWireFrame(wireBytes,
                                            (uint16_t)(asciiLength / 2U),
                                            0U,
                                            decoded,
                                            (uint16_t)sizeof(decoded));
        }

        if ((decodedLength != 0U) &&
            (decodedFrameIsValid(decoded, decodedLength) != 0U))
        {
            packetSizeForValidation = decodedLength;
            Process_Standard_Packet(decoded);
            return;
        }
    }
}

void Process_Standard_Packet(uint8_t *packet)
{
    int8_t row;
    uint8_t command;
    uint16_t address;

    if ((packet == NULL) || (packetSizeForValidation < 9U) ||
        (decodedFrameIsValid(packet, packetSizeForValidation) == 0U))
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
        powerResponseCounter[(uint8_t)row]++;
    }
    else if ((command == 0x11U) && (packetSizeForValidation >= 22U))
    {
        const uint8_t rawAtt = packet[21];

        /* Command 0x11 provides VSWR, ON/OFF and ATT in half-dB raw units. */
        amplifierData[(uint8_t)row].vswr = (float)packet[19] / 10.0f;
        amplifierData[(uint8_t)row].powerOn =
            ((packet[7] & 0x80U) != 0U) ? 1U : 0U;
        amplifierData[(uint8_t)row].powerStateValid = 1U;
        statusResponseCounter[(uint8_t)row]++;

        if (((rawAtt & 0x01U) == 0U) &&
            (rawAtt >= (uint8_t)(RS485_ATT_MIN_VALUE * 2U)) &&
            (rawAtt <= (uint8_t)(RS485_ATT_MAX_VALUE * 2U)))
        {
            amplifierData[(uint8_t)row].attValue = (uint8_t)(rawAtt / 2U);
            amplifierData[(uint8_t)row].attValid = 1U;
            attResponseCounter[(uint8_t)row]++;
        }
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
    updateOnlineTimeouts();

    /* While the protected settings page is open, normal page polling is stopped. */
    if (communicationMode == RS485_MODE_SETTINGS)
    {
        processSettingsMode();
        return;
    }

    if (startupScanActive != 0U)
    {
        processStartupScan();
        return;
    }

    if (controlPhase != RS485_CONTROL_IDLE)
    {
        processControlTransaction();
        return;
    }

    if (exchangeFrame(Par_messages[current_msg], Tx_Size) != 0U)
    {
        Smart_Process_Data(rx_buffer, Number_of_Bytes);
    }

    finishExchange();
    current_msg = (uint8_t)((current_msg + 1U) % total_msgs);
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

uint8_t RS485_RequestPowerState(uint8_t deviceIndex, uint8_t desiredOn)
{
    if ((deviceIndex >= RS485_DEVICE_COUNT) ||
        (communicationMode != RS485_MODE_NORMAL) ||
        (startupScanActive != 0U) ||
        (controlPhase != RS485_CONTROL_IDLE) ||
        (controlConfig[deviceIndex].controlAvailable == 0U) ||
        (amplifierData[deviceIndex].online == 0U) ||
        (amplifierData[deviceIndex].powerStateValid == 0U))
    {
        return 0U;
    }

    controlDeviceIndex = deviceIndex;
    controlDesiredOn = (desiredOn != 0U) ? 1U : 0U;
    controlAttemptCount = 0U;
    controlSawValidCommunication = 0U;
    controlPhase = RS485_CONTROL_SEND_COMMAND;
    setAllControlBusy(1U);

    return 1U;
}

uint8_t RS485_EnterSettingsMode(void)
{
    if (communicationMode == RS485_MODE_SETTINGS)
    {
        return 1U;
    }

    /* Never abandon an ON/OFF transaction in the middle of its verification. */
    if (controlPhase != RS485_CONTROL_IDLE)
    {
        return 0U;
    }

    communicationMode = RS485_MODE_SETTINGS;
    settingsPhase = RS485_SETTINGS_PHASE_IDLE;
    settingsAttemptCount = 0U;
    settingsRequestedAtt = RS485_ATT_MIN_VALUE;
    settingsData.selectedDevice = RS485_SETTINGS_NO_DEVICE;
    settingsData.busy = 0U;
    settingsData.attValid = 0U;
    settingsData.powerValid = 0U;
    settingsData.attValue = RS485_ATT_MIN_VALUE;
    settingsData.power = 0.0f;
    settingsData.status = (uint8_t)RS485_SETTINGS_STATUS_SELECT_AMPLIFIER;
    markSettingsUpdated();

    /* ON/OFF buttons on the first page remain locked for the whole settings mode. */
    setAllControlBusy(1U);
    return 1U;
}

uint8_t RS485_ExitSettingsMode(void)
{
    if (communicationMode != RS485_MODE_SETTINGS)
    {
        return 1U;
    }

    /* The Back button is disabled while busy, and this check is the final guard. */
    if ((settingsData.busy != 0U) ||
        (settingsPhase != RS485_SETTINGS_PHASE_IDLE))
    {
        return 0U;
    }

    communicationMode = RS485_MODE_NORMAL;
    settingsData.selectedDevice = RS485_SETTINGS_NO_DEVICE;
    settingsData.status = (uint8_t)RS485_SETTINGS_STATUS_SELECT_AMPLIFIER;
    settingsData.updated = 1U;
    current_msg = 0U;

    setAllControlBusy((startupScanActive != 0U) ? 1U : 0U);
    return 1U;
}

uint8_t RS485_SettingsSelectDevice(uint8_t deviceIndex)
{
    if ((communicationMode != RS485_MODE_SETTINGS) ||
        (deviceIndex >= RS485_DEVICE_COUNT) ||
        (settingsData.busy != 0U) ||
        (settingsPhase != RS485_SETTINGS_PHASE_IDLE))
    {
        return 0U;
    }

    settingsData.selectedDevice = deviceIndex;
    settingsData.busy = 1U;
    settingsData.attValid = 0U;
    settingsData.powerValid = 0U;
    settingsData.attValue = RS485_ATT_MIN_VALUE;
    settingsData.power = 0.0f;
    settingsData.status = (uint8_t)RS485_SETTINGS_STATUS_READING;
    settingsAttemptCount = 0U;
    settingsPhase = RS485_SETTINGS_PHASE_READ_ATT;
    markSettingsUpdated();
    return 1U;
}

uint8_t RS485_SettingsRequestAtt(uint8_t deviceIndex, uint8_t attValue)
{
    if ((communicationMode != RS485_MODE_SETTINGS) ||
        (deviceIndex >= RS485_DEVICE_COUNT) ||
        (settingsData.selectedDevice != deviceIndex) ||
        (settingsData.busy != 0U) ||
        (settingsPhase != RS485_SETTINGS_PHASE_IDLE) ||
        (settingsData.attValid == 0U) ||
        (settingsData.powerValid == 0U) ||
        (attValue < RS485_ATT_MIN_VALUE) ||
        (attValue > RS485_ATT_MAX_VALUE) ||
        (attValue == settingsData.attValue))
    {
        return 0U;
    }

    settingsRequestedAtt = attValue;
    settingsAttemptCount = 0U;
    settingsData.busy = 1U;
    settingsData.status = (uint8_t)RS485_SETTINGS_STATUS_SETTING;
    settingsPhase = RS485_SETTINGS_PHASE_SEND_ATT;
    markSettingsUpdated();
    return 1U;
}

uint8_t RS485_GetSettingsData(RS485_SettingsData *data)
{
    if ((data == NULL) || (settingsData.updated == 0U))
    {
        return 0U;
    }

    *data = settingsData;
    settingsData.updated = 0U;
    return 1U;
}
