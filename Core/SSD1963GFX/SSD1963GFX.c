/*
 * SSD1963GFX.c
 *
 *  Created on: Jun 17, 2026
 *      Author: R.K
 */

#include "SSD1963GFX.h"
#include <string.h>

extern UART_HandleTypeDef huart1;

uint16_t Number_of_Bytes = 0;
const uint8_t total_msgs = 8;

uint8_t amp_status_GPS[Tx_Size] =   {0x7E, 0x08, 0x09, 0xDB, 0xFF, 0x00, 0xC0, 0x67, 0x7F};
uint8_t amp_status_H[Tx_Size] =     {0x7E, 0x08, 0x0B, 0xDB, 0xFF, 0x00, 0xA8, 0x8A, 0x7F};
uint8_t amp_status_L[Tx_Size] =     {0x7E, 0x08, 0x0A, 0xDB, 0xFF, 0x00, 0x1C, 0xFC, 0x7F};
uint8_t amp_status_D[Tx_Size] =     {0x7E, 0x08, 0x07, 0xDB, 0xFF, 0x00, 0x9A, 0xC5, 0x7F};
uint8_t amp_VSWR_GPS[Tx_Size] =     {0x7E, 0x08, 0x09, 0x11, 0xFF, 0x00, 0xF6, 0x86, 0x7F};
uint8_t amp_VSWR_H[Tx_Size] =       {0x7E, 0x08, 0x0B, 0x11, 0xFF, 0x00, 0x9E, 0x6B, 0x7F};
uint8_t amp_VSWR_L[Tx_Size] =       {0x7E, 0x08, 0x0A, 0x11, 0xFF, 0x00, 0x2A, 0x1D, 0x7F};
uint8_t amp_VSWR_D[Tx_Size] =       {0x7E, 0x08, 0x07, 0x11, 0xFF, 0x00, 0xAC, 0x24, 0x7F};

uint8_t* Par_messages[] = {amp_status_GPS, amp_VSWR_GPS, amp_status_H, amp_VSWR_H,
                           amp_status_L, amp_VSWR_L, amp_status_D, amp_VSWR_D};

uint8_t rx_buffer[Rx_Size] = {0};

// مصفوفات تخزين البيانات لكل آلة (الأعمدة الأربعة)
uint16_t temp_matrix[4]  = {0, 0, 0, 0};
uint16_t v_matrix[4]     = {0, 0, 0, 0};
uint16_t power_matrix[4] = {0, 0, 0, 0};
uint8_t status_matrix[4] = {0, 0, 0, 0}; // 0=Stop, 1=Run, 2=Error

uint8_t CharToHex(char c) {
    if (c >= '0' && c <= '9') return (uint8_t)(c - '0');
    if (c >= 'A' && c <= 'F') return (uint8_t)(c - 'A' + 10);
    if (c >= 'a' && c <= 'f') return (uint8_t)(c - 'a' + 10);
    return 0;
}

void Convert_ASCII_To_Bytes(uint8_t *ascii_in, uint8_t *bytes_out, uint16_t ascii_len) {
    for (uint16_t i = 0; i < ascii_len; i += 2) {
        uint8_t high = CharToHex((char)ascii_in[i]);
        uint8_t low  = CharToHex((char)ascii_in[i+1]);
        bytes_out[i/2] = (uint8_t)((high << 4) | low);
    }
}

void Smart_Process_Data(uint8_t *raw_data, uint16_t size) {
    for (uint16_t i = 0; i < (size - 4); i++) {
        if (raw_data[i] == 0x7E || (raw_data[i] == '7' && raw_data[i+1] == 'E')) {
            uint8_t final_packet[64] = {0};

            if (raw_data[i] == '7') {
                uint16_t remaining_ascii = (size - i > 60) ? 60 : (size - i);
                Convert_ASCII_To_Bytes(&raw_data[i], final_packet, remaining_ascii);
            }
            else {
                uint16_t remaining_bytes = (size - i > 32) ? 32 : (size - i);
                memcpy(final_packet, &raw_data[i], remaining_bytes);
            }
            Process_Standard_Packet(final_packet);
            break;
        }
    }
}

void Process_Standard_Packet(uint8_t *packet)
{
    if (packet[0] != 0x7E) return;

    int row = -1;
    uint16_t address = (packet[1] << 8) | packet[2];

    if      (address == 0x0809) row = 0; // GPS
    else if (address == 0x080B) row = 1; // WIFI.H
    else if (address == 0x080A) row = 2; // WIFI.L
    else if (address == 0x0807) row = 3; // D900

    if (row == -1) return;

    uint8_t cmd = packet[3];

    if (cmd == 0xDB)
    {
        power_matrix[row] = (packet[7] << 8) | packet[6];
        temp_matrix[row]  = packet[17];

        // هنا يمكنك استخراج الـ Status الفعلي من البايت المسؤول عنه في الفريم، كمثال سأضعه بايت 4:
        // status_matrix[row] = packet[4];
        // مؤقتاً سنقوم بعمل محاكاة للـ status ليعطي ألواناً مختلفة للتجربة:
        status_matrix[row] = row % 3;
    }
    else if (cmd == 0x11)
    {
        v_matrix[row] = packet[19]; // هذه القيمة سيتم تقسيمها على 10 في كود الـ C++ لاحقاً
    }
}

void RS485_SafeTransmit(uint8_t *data, uint16_t size) {
    HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_SET);
    HAL_UART_Transmit(&huart1, data, size, 50);
    while (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_TC) == RESET);
    for(volatile int i=0; i<500; i++);
    HAL_GPIO_WritePin(EN_GPIO_Port, EN_Pin, GPIO_PIN_RESET);
}

// دالة إرسال الطلب بشكل منفصل ومباشر (تحضير المستقبل للـ State Machine)
void RS485_Send_Query(uint8_t msg_index) {
    memset(rx_buffer, 0, sizeof(rx_buffer));
    __HAL_UART_CLEAR_OREFLAG(&huart1);

    // إرسال الطلب
    RS485_SafeTransmit(Par_messages[msg_index], Tx_Size);

    // تفعيل الاستقبال غير الحظري عبر الـ Interrupt حتى مهلة الـ IDLE
    HAL_UARTEx_ReceiveToIdle_IT(&huart1, rx_buffer, Rx_Size);
}


void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART1) // تأكد من اسم اليوارت المستخدم للـ RS485
    {
        // معالجة البيانات فوراً عند استقبال الفريم بالخلفية
        Smart_Process_Data(rx_buffer, Size);
    }
}
