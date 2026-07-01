/*
 * SSD1963GFX.h
 *
 *  Created on: Jun 17, 2026
 *      Author: R.K
 */

#ifndef __SSD1963_H__
#define __SSD1963_H__

#include "main.h"
#include "gpio.h"
#include "usart.h"

// الـ Buffers والأحجام
#define Rx_Size 62
#define Tx_Size 9

// المتغيرات المشتركة لتعبر إلى كود الـ C++ (Model)
extern uint16_t temp_matrix[4];
extern uint16_t v_matrix[4];
extern uint16_t power_matrix[4];
extern uint8_t status_matrix[4]; // مصفوفة لتخزين الـ status الحالي (0=Stop, 1=Run, 2=Error)

// الفانكشنز الأساسية
void Smart_Process_Data(uint8_t *raw_data, uint16_t size);
void Process_Standard_Packet(uint8_t *packet);
void RS485_SafeTransmit(uint8_t *data, uint16_t size);

// دالة الإرسال الدورية الجديدة غير الحظرية
void RS485_Send_Query(uint8_t msg_index);

#endif /* SSD1963GFX_H_ */
