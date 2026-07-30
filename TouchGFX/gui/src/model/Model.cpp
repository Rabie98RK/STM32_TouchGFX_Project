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
                                              data.online != 0U,
                                              data.powerOn != 0U,
                                              data.powerStateValid != 0U,
                                              data.controlAvailable != 0U,
                                              data.controlBusy != 0U);
            }
        }

        RS485_SettingsData settings;
        if (RS485_GetSettingsData(&settings) != 0U)
        {
            modelListener->onSettingsDataChanged(settings.selectedDevice,
                                                 settings.busy != 0U,
                                                 settings.attValid != 0U,
                                                 settings.powerValid != 0U,
                                                 settings.attValue,
                                                 settings.power,
                                                 settings.status);
        }
    }
#endif
}

bool Model::requestPowerState(uint8_t deviceIndex, bool desiredOn)
{
#ifndef SIMULATOR
    return RS485_RequestPowerState(deviceIndex, desiredOn ? 1U : 0U) != 0U;
#else
    (void)deviceIndex;
    (void)desiredOn;
    return false;
#endif
}

bool Model::enterSettingsMode()
{
#ifndef SIMULATOR
    return RS485_EnterSettingsMode() != 0U;
#else
    return true;
#endif
}

bool Model::exitSettingsMode()
{
#ifndef SIMULATOR
    return RS485_ExitSettingsMode() != 0U;
#else
    return true;
#endif
}

bool Model::selectSettingsDevice(uint8_t deviceIndex)
{
#ifndef SIMULATOR
    return RS485_SettingsSelectDevice(deviceIndex) != 0U;
#else
    (void)deviceIndex;
    return false;
#endif
}

bool Model::requestAttValue(uint8_t deviceIndex, uint8_t attValue)
{
#ifndef SIMULATOR
    return RS485_SettingsRequestAtt(deviceIndex, attValue) != 0U;
#else
    (void)deviceIndex;
    (void)attValue;
    return false;
#endif
}
