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

void screenPresenter::onDataReceived(uint8_t row, float amp, float freq, float pow, float vswr, float temp, int status)
{
    view.updateRowData(row, amp, freq, pow, vswr, temp, status);
}
