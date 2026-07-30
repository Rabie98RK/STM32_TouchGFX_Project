#include <gui/screen_screen/screenView.hpp>
#include <touchgfx/Color.hpp>

namespace
{
void formatOneDecimal(Unicode::UnicodeChar* buffer, uint16_t size, float value)
{
    const int32_t scaled = (int32_t)(value * 10.0f + (value >= 0.0f ? 0.5f : -0.5f));
    const int32_t fraction = scaled < 0 ? -(scaled % 10) : scaled % 10;
    Unicode::snprintf(buffer, size, "%d.%d", scaled / 10, fraction);
}

void formatTwoDecimals(Unicode::UnicodeChar* buffer, uint16_t size, float value)
{
    const int32_t scaled = (int32_t)(value * 100.0f + (value >= 0.0f ? 0.5f : -0.5f));
    const int32_t fraction = scaled < 0 ? -(scaled % 100) : scaled % 100;
    Unicode::snprintf(buffer, size, "%d.%02d", scaled / 100, fraction);
}
}

screenView::screenView()
    : toggleButtonCallback(this, &screenView::toggleButtonCallbackHandler)
{
    for (uint8_t index = 0U; index < 4U; index++)
    {
        rowOnline[index] = false;
        rowPowerOn[index] = false;
        rowPowerStateValid[index] = false;
        rowControlAvailable[index] = false;
        rowControlBusy[index] = true;
    }
}

void screenView::setupScreen()
{
    screenViewBase::setupScreen();

    /* Button callbacks only submit requests. They never access UART directly. */
    toggleButtonRow1.setAction(toggleButtonCallback);
    toggleButtonRow2.setAction(toggleButtonCallback);
    toggleButtonRow3.setAction(toggleButtonCallback);
    toggleButtonRow4.setAction(toggleButtonCallback);

    /* Unknown startup state is always shown as OFF and disabled. */
    toggleButtonRow1.forceState(false);
    toggleButtonRow2.forceState(false);
    toggleButtonRow3.forceState(false);
    toggleButtonRow4.forceState(false);
    disableAllPowerButtons();
    toggleButtonRow1.invalidate();
    toggleButtonRow2.invalidate();
    toggleButtonRow3.invalidate();
    toggleButtonRow4.invalidate();

    /* The protocol names remain permanently visible in the existing AMP widgets. */
    Unicode::strncpy(txtAmpRow1Buffer, "GPS", TXTAMPROW1_SIZE);
    Unicode::strncpy(txtAmpRow2Buffer, "WIFI.H", TXTAMPROW2_SIZE);
    Unicode::strncpy(txtAmpRow3Buffer, "WIFI.L", TXTAMPROW3_SIZE);
    Unicode::strncpy(txtAmpRow4Buffer, "D900", TXTAMPROW4_SIZE);
    txtAmpRow1.invalidate();
    txtAmpRow2.invalidate();
    txtAmpRow3.invalidate();
    txtAmpRow4.invalidate();

    updateRowData(1U, 0.0f, 0.0f, 0.0f, 0.0f,
                  false, false, false, false, true);
    updateRowData(2U, 0.0f, 0.0f, 0.0f, 0.0f,
                  false, false, false, false, true);
    updateRowData(3U, 0.0f, 0.0f, 0.0f, 0.0f,
                  false, false, false, true, true);
    updateRowData(4U, 0.0f, 0.0f, 0.0f, 0.0f,
                  false, false, false, false, true);
}

void screenView::tearDownScreen()
{
    screenViewBase::tearDownScreen();
}

void screenView::disableAllPowerButtons()
{
    toggleButtonRow1.setTouchable(false);
    toggleButtonRow2.setTouchable(false);
    toggleButtonRow3.setTouchable(false);
    toggleButtonRow4.setTouchable(false);
}

void screenView::updatePowerButton(uint8_t rowNumber,
                                   bool online,
                                   bool powerOn,
                                   bool powerStateValid,
                                   bool controlAvailable,
                                   bool controlBusy)
{
    if ((rowNumber == 0U) || (rowNumber > 4U))
    {
        return;
    }

    const uint8_t index = (uint8_t)(rowNumber - 1U);
    const bool visualOn = online && powerStateValid && powerOn;
    const bool touchable = online &&
                           powerStateValid &&
                           controlAvailable &&
                           !controlBusy;

    rowOnline[index] = online;
    rowPowerOn[index] = powerOn;
    rowPowerStateValid[index] = powerStateValid;
    rowControlAvailable[index] = controlAvailable;
    rowControlBusy[index] = controlBusy;

    switch (rowNumber)
    {
        case 1U:
            toggleButtonRow1.forceState(visualOn);
            toggleButtonRow1.setTouchable(touchable);
            toggleButtonRow1.invalidate();
            break;

        case 2U:
            toggleButtonRow2.forceState(visualOn);
            toggleButtonRow2.setTouchable(touchable);
            toggleButtonRow2.invalidate();
            break;

        case 3U:
            toggleButtonRow3.forceState(visualOn);
            toggleButtonRow3.setTouchable(touchable);
            toggleButtonRow3.invalidate();
            break;

        case 4U:
            toggleButtonRow4.forceState(visualOn);
            toggleButtonRow4.setTouchable(touchable);
            toggleButtonRow4.invalidate();
            break;

        default:
            break;
    }
}

void screenView::toggleButtonCallbackHandler(const touchgfx::AbstractButton& source)
{
    uint8_t deviceIndex;

    if (&source == &toggleButtonRow1)
    {
        deviceIndex = 0U;
    }
    else if (&source == &toggleButtonRow2)
    {
        deviceIndex = 1U;
    }
    else if (&source == &toggleButtonRow3)
    {
        deviceIndex = 2U;
    }
    else if (&source == &toggleButtonRow4)
    {
        deviceIndex = 3U;
    }
    else
    {
        return;
    }

    /*
     * ToggleButton changes its bitmap before executing this callback.
     * Immediately restore the last confirmed state; never show an optimistic state.
     */
    updatePowerButton((uint8_t)(deviceIndex + 1U),
                      rowOnline[deviceIndex],
                      rowPowerOn[deviceIndex],
                      rowPowerStateValid[deviceIndex],
                      rowControlAvailable[deviceIndex],
                      rowControlBusy[deviceIndex]);

    if (!rowOnline[deviceIndex] ||
        !rowPowerStateValid[deviceIndex] ||
        !rowControlAvailable[deviceIndex] ||
        rowControlBusy[deviceIndex] ||
        (presenter == 0))
    {
        return;
    }

    const bool desiredOn = !rowPowerOn[deviceIndex];

    if (presenter->requestPowerState(deviceIndex, desiredOn))
    {
        /* The four amplifiers share one RS485 bus, so disable every control. */
        for (uint8_t index = 0U; index < 4U; index++)
        {
            rowControlBusy[index] = true;
        }
        disableAllPowerButtons();
    }
}

void screenView::updateRowData(uint8_t rowNumber,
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
    const touchgfx::colortype statusColor = online
        ? touchgfx::Color::getColorFromRGB(0, 255, 0)
        : touchgfx::Color::getColorFromRGB(255, 0, 0);
    const char* statusText = online ? "Online" : "Offline";

    switch (rowNumber)
    {
        case 1U:
            formatOneDecimal(txtPowRow1Buffer, TXTPOWROW1_SIZE, power);
            formatTwoDecimals(txtVswRow1Buffer, TXTVSWROW1_SIZE, vswr);
            formatOneDecimal(txtTemRow1Buffer, TXTTEMROW1_SIZE, temperature);
            Unicode::strncpy(txtStaRow1Buffer, statusText, TXTSTAROW1_SIZE);
            txtPowRow1.invalidate(); txtVswRow1.invalidate();
            txtTemRow1.invalidate(); txtStaRow1.invalidate();
            circleStatusRow1Painter.setColor(statusColor);
            circleStatusRow1.setPainter(circleStatusRow1Painter);
            circleStatusRow1.invalidate();
            break;

        case 2U:
            formatOneDecimal(txtPowRow2Buffer, TXTPOWROW2_SIZE, power);
            formatTwoDecimals(txtVswRow2Buffer, TXTVSWROW2_SIZE, vswr);
            formatOneDecimal(txtTemRow2Buffer, TXTTEMROW2_SIZE, temperature);
            Unicode::strncpy(txtStaRow2Buffer, statusText, TXTSTAROW2_SIZE);
            txtPowRow2.invalidate(); txtVswRow2.invalidate();
            txtTemRow2.invalidate(); txtStaRow2.invalidate();
            circleStatusRow2Painter.setColor(statusColor);
            circleStatusRow2.setPainter(circleStatusRow2Painter);
            circleStatusRow2.invalidate();
            break;

        case 3U:
            formatOneDecimal(txtPowRow3Buffer, TXTPOWROW3_SIZE, power);
            formatTwoDecimals(txtVswRow3Buffer, TXTVSWROW3_SIZE, vswr);
            formatOneDecimal(txtTemRow3Buffer, TXTTEMROW3_SIZE, temperature);
            Unicode::strncpy(txtStaRow3Buffer, statusText, TXTSTAROW3_SIZE);
            txtPowRow3.invalidate(); txtVswRow3.invalidate();
            txtTemRow3.invalidate(); txtStaRow3.invalidate();
            circleStatusRow3Painter.setColor(statusColor);
            circleStatusRow3.setPainter(circleStatusRow3Painter);
            circleStatusRow3.invalidate();
            break;

        case 4U:
            formatOneDecimal(txtPowRow4Buffer, TXTPOWROW4_SIZE, power);
            formatTwoDecimals(txtVswRow4Buffer, TXTVSWROW4_SIZE, vswr);
            formatOneDecimal(txtTemRow4Buffer, TXTTEMROW4_SIZE, temperature);
            Unicode::strncpy(txtStaRow4Buffer, statusText, TXTSTAROW4_SIZE);
            txtPowRow4.invalidate(); txtVswRow4.invalidate();
            txtTemRow4.invalidate(); txtStaRow4.invalidate();
            circleStatusRow4Painter.setColor(statusColor);
            circleStatusRow4.setPainter(circleStatusRow4Painter);
            circleStatusRow4.invalidate();
            break;

        default:
            return;
    }

    updatePowerButton(rowNumber,
                      online,
                      powerOn,
                      powerStateValid,
                      controlAvailable,
                      controlBusy);
}
