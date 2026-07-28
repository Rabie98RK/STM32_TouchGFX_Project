#include <gui/model/Model.hpp>
#include <gui/model/ModelListener.hpp>

#ifndef SIMULATOR
extern "C"
{
#include "rs485.h"
}
#endif

Model::Model() : modelListener(0)
{
}

void Model::tick()
{
#ifndef SIMULATOR
    if (modelListener != 0)
    {
        for (uint8_t deviceIndex = 0U; deviceIndex < RS485_DEVICE_COUNT; deviceIndex++)
        {
            RS485_AmplifierData data;
            if (RS485_GetAmplifierData(deviceIndex, &data) != 0U)
            {
                modelListener->onDataReceived((uint8_t)(deviceIndex + 1U),
                                              0.0f,
                                              data.power,
                                              data.vswr,
                                              data.temperature,
                                              data.online != 0U);
            }
        }
    }
#endif
}
