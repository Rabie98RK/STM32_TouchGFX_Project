#ifndef SCREENVIEW_HPP
#define SCREENVIEW_HPP

#include <gui_generated/screen_screen/screenViewBase.hpp>
#include <touchgfx/Callback.hpp>
#include <touchgfx/widgets/AbstractButton.hpp>
#include <stdint.h>

class screenView : public screenViewBase
{
public:
    screenView();
    virtual ~screenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    void updateRowData(uint8_t rowNumber,
                       float frequency,
                       float power,
                       float vswr,
                       float temperature,
                       bool online,
                       bool powerOn,
                       bool powerStateValid,
                       bool controlAvailable,
                       bool controlBusy);

protected:
    touchgfx::Callback<screenView, const touchgfx::AbstractButton&> toggleButtonCallback;

    bool rowOnline[4];
    bool rowPowerOn[4];
    bool rowPowerStateValid[4];
    bool rowControlAvailable[4];
    bool rowControlBusy[4];

    void toggleButtonCallbackHandler(const touchgfx::AbstractButton& source);
    void updatePowerButton(uint8_t rowNumber,
                           bool online,
                           bool powerOn,
                           bool powerStateValid,
                           bool controlAvailable,
                           bool controlBusy);
    void disableAllPowerButtons();
};

#endif // SCREENVIEW_HPP
