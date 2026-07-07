#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

// استدعاء ملفات الـ C
extern "C" {
#ifndef SIMULATOR
#include "SSD1963GFX.h"
#endif
// سيتم لاحقاً جلب بايتات الـ UART إلى هنا
}

Model::Model() : modelListener(0)
{
    // وضع القيم الافتراضية للأسطر الأربعة (كما في تصميمك بالضبط)
    // السطر الأول
//    machines[0] = {15.1f, 50.0f, 120.5f, 1.10f, 45.0f, 1}; // يعمل 🟢
//    // السطر الثاني
//    machines[1] = {10.5f, 49.7f, 95.0f,  1.29f, 38.2f, 2}; // تحذير 🟡
//    // السطر الثالث
//    machines[2] = {12.0f, 50.0f, 110.0f, 1.20f, 40.5f, 1}; // يعمل 🟢
//    // السطر الرابع
//    machines[3] = {0.0f,  0.0f,  0.0f,   0.00f, 25.0f, 0}; // متوقف 🔴
}

void Model::tick()
{
    static uint8_t current_msg_index = 0;
    static uint8_t state = 0;
    static uint8_t tick_counter = 0;

    // State Machine لإدارة الـ RS485
    // (بقي كما هو، وسيتم ربط البيانات به في الخطوة القادمة)
    switch (state)
    {
        case 0:
            // RS485_Send_Query(current_msg_index); // تم التعليق مؤقتاً
            tick_counter = 0;
            state = 1;
            break;

        case 1:
            tick_counter++;
            if (tick_counter >= 1)
            {
                current_msg_index = (current_msg_index + 1) % 4; // تم التعديل إلى 4 آلات
                state = 0;
            }
            break;
    }

    // تحديث الشاشة بشكل مستمر ودوري بكل القيم المخزنة في هيكل البيانات
    if (modelListener != 0)
    {
        // نمر على الأسطر الأربعة ونرسل بياناتها إلى الـ Presenter
        for (uint8_t row = 0; row < 4; row++)
        {
            // نرسل row + 1 لأنك برمجت دالة updateRowData في الـ View لتبدأ من 1
            modelListener->onDataReceived(
                row + 1,
                machines[row].amp,
                machines[row].freq,
                machines[row].power,
                machines[row].vswr,
                machines[row].temp,
                machines[row].status
            );
        }
    }
}
