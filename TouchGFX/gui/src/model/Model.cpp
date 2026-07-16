#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

extern "C" {
#ifndef SIMULATOR
#include "rs485.h"
#endif
}

Model::Model() : modelListener(0)
{
    dataReceived[0] = false;
    dataReceived[1] = false;
    dataReceived[2] = false;
    dataReceived[3] = false;
}

void Model::tick()
{
#ifndef SIMULATOR
    // هذا الجزء سيعمل فقط على لوحة STM32 الحقيقية
    if (modelListener == 0) return;

    for (uint8_t dev = 0; dev < RS485_DEVICE_COUNT; dev++)
    {
        if (rs485DeviceData[dev].updated)
        {
            rs485DeviceData[dev].updated = 0;

            machines[dev].power  = rs485DeviceData[dev].power;
            machines[dev].vswr   = rs485DeviceData[dev].vswr;
            machines[dev].temp   = rs485DeviceData[dev].temp;
            machines[dev].status = rs485DeviceData[dev].online ? 1 : 0;
            machines[dev].amp    = 0.0f;
            machines[dev].freq   = 0.0f;

            dataReceived[dev] = true;

            modelListener->onDataReceived(
                dev + 1,
                machines[dev].amp,
                machines[dev].freq,
                machines[dev].power,
                machines[dev].vswr,
                machines[dev].temp,
                machines[dev].status
            );
        }
    }
#else
    // هذا الجزء سيعمل فقط داخل المحاكي (Simulator) على الويندوز
    // وضعنا كوداً تجريبياً بسيطاً حتى ترى أرقاماً تتغير على الشاشة أثناء المحاكاة
    static int tickCounter = 0;
    tickCounter++;

    if (tickCounter >= 60) // كل ثانية تقريباً (عند 60 إطار في الثانية)
    {
        tickCounter = 0;
        if (modelListener != 0)
        {
            // نرسل بيانات وهمية للمحاكي لتجربة الواجهة وتحديث الشاشة تلقائياً
            modelListener->onDataReceived(
                1,      // رقم الجهاز الأول
                1.5f,   // التيار (Amp)
                88.1f,  // التردد (Freq)
                250,    // القدرة (Power)
                1.2f,   // الـ VSWR
                42,     // الحرارة (Temp)
                1       // الحالة (Online)
            );
        }
    }
#endif
}
