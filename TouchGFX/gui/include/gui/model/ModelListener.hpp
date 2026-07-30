#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include <gui/model/Model.hpp>
#include <stdint.h>

class ModelListener
{
public:
    ModelListener() : model(0) {}
    virtual ~ModelListener() {}

    void bind(Model* m)
    {
        model = m;
    }

    virtual void onDataReceived(uint8_t row,
                                float frequency,
                                float power,
                                float vswr,
                                float temperature,
                                bool online,
                                bool powerOn,
                                bool powerStateValid,
                                bool controlAvailable,
                                bool controlBusy) {}

    virtual void onSettingsDataChanged(uint8_t selectedDevice,
                                       bool busy,
                                       bool attValid,
                                       bool powerValid,
                                       uint8_t attValue,
                                       float power,
                                       uint8_t status) {}

protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
