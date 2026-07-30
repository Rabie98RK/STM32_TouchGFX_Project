#include <gui/set_screen_screen/Set_ScreenView.hpp>
#include <gui/set_screen_screen/Set_ScreenPresenter.hpp>

Set_ScreenPresenter::Set_ScreenPresenter(Set_ScreenView& v)
    : view(v)
{
}

void Set_ScreenPresenter::activate()
{
}

void Set_ScreenPresenter::deactivate()
{
}

void Set_ScreenPresenter::onSettingsDataChanged(uint8_t selectedDevice,
                                                bool busy,
                                                bool attValid,
                                                bool powerValid,
                                                uint8_t attValue,
                                                float power,
                                                uint8_t status)
{
    view.updateSettingsData(selectedDevice,
                            busy,
                            attValid,
                            powerValid,
                            attValue,
                            power,
                            status);
}

bool Set_ScreenPresenter::enterSettingsMode()
{
    return model->enterSettingsMode();
}

bool Set_ScreenPresenter::exitSettingsMode()
{
    return model->exitSettingsMode();
}

bool Set_ScreenPresenter::selectDevice(uint8_t deviceIndex)
{
    return model->selectSettingsDevice(deviceIndex);
}

bool Set_ScreenPresenter::setAttValue(uint8_t deviceIndex, uint8_t attValue)
{
    return model->requestAttValue(deviceIndex, attValue);
}
