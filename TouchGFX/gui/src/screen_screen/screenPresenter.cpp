#include <gui/screen_screen/screenPresenter.hpp>
#include <gui/screen_screen/screenView.hpp>

screenPresenter::screenPresenter(screenView& v)
    : view(v)
{
}

void screenPresenter::activate()
{
}

void screenPresenter::deactivate()
{
}

void screenPresenter::onDataReceived(uint8_t row,
                                     float frequency,
                                     float power,
                                     float vswr,
                                     float temperature,
                                     bool online,
                                     bool powerOn,
                                     bool powerStateValid,
                                     bool controlAvailable,
                                     bool controlBusy)
{
    view.updateRowData(row,
                       frequency,
                       power,
                       vswr,
                       temperature,
                       online,
                       powerOn,
                       powerStateValid,
                       controlAvailable,
                       controlBusy);
}

bool screenPresenter::requestPowerState(uint8_t deviceIndex, bool desiredOn)
{
    return model->requestPowerState(deviceIndex, desiredOn);
}
