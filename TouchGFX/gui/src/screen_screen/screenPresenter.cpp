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
                                     bool online)
{
    view.updateRowData(row, frequency, power, vswr, temperature, online);
}
