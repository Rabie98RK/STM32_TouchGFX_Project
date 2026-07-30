#ifndef SET_SCREENVIEW_HPP
#define SET_SCREENVIEW_HPP

#include <gui_generated/set_screen_screen/Set_ScreenViewBase.hpp>
#include <gui/set_screen_screen/Set_ScreenPresenter.hpp>
#include <touchgfx/Callback.hpp>
#include <touchgfx/containers/buttons/AbstractButtonContainer.hpp>
#include <stdint.h>

class Set_ScreenView : public Set_ScreenViewBase
{
public:
    Set_ScreenView();
    virtual ~Set_ScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    void updateSettingsData(uint8_t selectedDevice,
                            bool busy,
                            bool attValid,
                            bool powerValid,
                            uint8_t attValue,
                            float power,
                            uint8_t status);

protected:
    static const uint8_t ATT_MIN_VALUE = 1U;
    static const uint8_t ATT_MAX_VALUE = 30U;
    static const uint8_t ATT_STEP_VALUE = 1U;
    static const uint8_t NO_DEVICE = 0xFFU;
    static const uint16_t STATUS_TEXT_SIZE = 24U;

    touchgfx::Callback<Set_ScreenView, const touchgfx::AbstractButtonContainer&> buttonCallback;
    touchgfx::Unicode::UnicodeChar statusTextBuffer[STATUS_TEXT_SIZE];

    uint8_t selectedDevice;
    uint8_t confirmedAttValue;
    uint8_t editAttValue;
    bool settingsBusy;
    bool attValueValid;
    bool powerValueValid;
    bool settingsModeEntered;
    uint8_t currentStatus;

    void buttonCallbackHandler(const touchgfx::AbstractButtonContainer& source);
    void selectAmplifier(uint8_t deviceIndex);
    void refreshDisplayedValues(float power);
    void refreshControls();
    void showStatus(const char* text, uint8_t red, uint8_t green, uint8_t blue);
};

#endif // SET_SCREENVIEW_HPP
