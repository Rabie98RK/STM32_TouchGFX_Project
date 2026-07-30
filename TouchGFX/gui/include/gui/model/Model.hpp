#ifndef MODEL_HPP
#define MODEL_HPP

#include <stdint.h>

class ModelListener;
class Model
{
public:
    enum SettingsStatus
    {
        SETTINGS_STATUS_SELECT_AMPLIFIER = 0,
        SETTINGS_STATUS_READING,
        SETTINGS_STATUS_READY,
        SETTINGS_STATUS_SETTING,
        SETTINGS_STATUS_SET_SUCCESS,
        SETTINGS_STATUS_NO_RESPONSE
    };

    Model();

    void bind(ModelListener* listener)
    {
        modelListener = listener;
    }

    void tick();
    bool requestPowerState(uint8_t deviceIndex, bool desiredOn);

    bool enterSettingsMode();
    bool exitSettingsMode();
    bool selectSettingsDevice(uint8_t deviceIndex);
    bool requestAttValue(uint8_t deviceIndex, uint8_t attValue);

protected:
    ModelListener* modelListener;
};

#endif // MODEL_HPP
