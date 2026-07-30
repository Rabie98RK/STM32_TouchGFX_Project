#ifndef SET_SCREENPRESENTER_HPP
#define SET_SCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>
#include <stdint.h>

using namespace touchgfx;

class Set_ScreenView;

class Set_ScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    Set_ScreenPresenter(Set_ScreenView& v);

    virtual void activate();
    virtual void deactivate();

    virtual void onSettingsDataChanged(uint8_t selectedDevice,
                                       bool busy,
                                       bool attValid,
                                       bool powerValid,
                                       uint8_t attValue,
                                       float power,
                                       uint8_t status);

    bool enterSettingsMode();
    bool exitSettingsMode();
    bool selectDevice(uint8_t deviceIndex);
    bool setAttValue(uint8_t deviceIndex, uint8_t attValue);

    virtual ~Set_ScreenPresenter() {}

private:
    Set_ScreenPresenter();
    Set_ScreenView& view;
};

#endif // SET_SCREENPRESENTER_HPP
