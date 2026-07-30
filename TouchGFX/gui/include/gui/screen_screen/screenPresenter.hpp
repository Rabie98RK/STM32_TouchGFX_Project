#ifndef SCREENPRESENTER_HPP
#define SCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>
#include <stdint.h>

using namespace touchgfx;

class screenView;

class screenPresenter : public Presenter, public ModelListener
{
public:
    screenPresenter(screenView& v);

    virtual void activate();
    virtual void deactivate();

    virtual void onDataReceived(uint8_t row,
                                float frequency,
                                float power,
                                float vswr,
                                float temperature,
                                bool online,
                                bool powerOn,
                                bool powerStateValid,
                                bool controlAvailable,
                                bool controlBusy);

    bool requestPowerState(uint8_t deviceIndex, bool desiredOn);

private:
    screenPresenter();
    screenView& view;
};

#endif // SCREENPRESENTER_HPP
