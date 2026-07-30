#include <gui/set_screen_screen/Set_ScreenView.hpp>
#include <touchgfx/Color.hpp>

namespace
{
void formatAtt(touchgfx::Unicode::UnicodeChar* buffer, uint16_t size, uint8_t value)
{
    touchgfx::Unicode::snprintf(buffer, size, "%u.0", value);
}

void formatPower(touchgfx::Unicode::UnicodeChar* buffer, uint16_t size, float value)
{
    const int32_t scaled = (int32_t)(value * 10.0f + (value >= 0.0f ? 0.5f : -0.5f));
    const int32_t fraction = scaled < 0 ? -(scaled % 10) : scaled % 10;
    touchgfx::Unicode::snprintf(buffer, size, "%d.%d", scaled / 10, fraction);
}
}

Set_ScreenView::Set_ScreenView()
    : buttonCallback(this, &Set_ScreenView::buttonCallbackHandler),
      selectedDevice(NO_DEVICE),
      confirmedAttValue(ATT_MIN_VALUE),
      editAttValue(ATT_MIN_VALUE),
      settingsBusy(false),
      attValueValid(false),
      powerValueValid(false),
      settingsModeEntered(false),
      currentStatus(Model::SETTINGS_STATUS_SELECT_AMPLIFIER)
{
    statusTextBuffer[0] = 0;
}

void Set_ScreenView::setupScreen()
{
    Set_ScreenViewBase::setupScreen();

    /* Override the generated Back transition so it cannot run while RS485 is busy. */
    btn_bake_s3.setAction(buttonCallback);
    btn_amp1.setAction(buttonCallback);
    btn_amp2.setAction(buttonCallback);
    btn_amp3.setAction(buttonCallback);
    btn_amp4.setAction(buttonCallback);
    btn_inc.setAction(buttonCallback);
    btn_dec.setAction(buttonCallback);
    btn_set.setAction(buttonCallback);

    /* The Designer buffer is intentionally replaced so all status messages fit. */
    textArea3.setWildcard(statusTextBuffer);

    selectedDevice = NO_DEVICE;
    confirmedAttValue = ATT_MIN_VALUE;
    editAttValue = ATT_MIN_VALUE;
    settingsBusy = false;
    attValueValid = false;
    powerValueValid = false;
    currentStatus = Model::SETTINGS_STATUS_SELECT_AMPLIFIER;

    formatAtt(txt_ATT_que_valBuffer, TXT_ATT_QUE_VAL_SIZE, 0U);
    formatAtt(txt_ATT_set_valBuffer, TXT_ATT_SET_VAL_SIZE, 0U);
    formatPower(txt_power_1Buffer, TXT_POWER_1_SIZE, 0.0f);
    txt_ATT_que_val.invalidate();
    txt_ATT_set_val.invalidate();
    txt_power_1.invalidate();

    showStatus("Select amplifier", 0U, 0U, 0U);

    settingsModeEntered = (presenter != 0) && presenter->enterSettingsMode();
    if (!settingsModeEntered)
    {
        showStatus("No response", 220U, 0U, 0U);
    }

    refreshControls();
}

void Set_ScreenView::tearDownScreen()
{
    Set_ScreenViewBase::tearDownScreen();
}

void Set_ScreenView::showStatus(const char* text,
                                uint8_t red,
                                uint8_t green,
                                uint8_t blue)
{
    touchgfx::Unicode::strncpy(statusTextBuffer, text, STATUS_TEXT_SIZE);
    statusTextBuffer[STATUS_TEXT_SIZE - 1U] = 0;
    textArea3.setColor(touchgfx::Color::getColorFromRGB(red, green, blue));
    textArea3.invalidate();
}

void Set_ScreenView::refreshDisplayedValues(float power)
{
    if (attValueValid)
    {
        formatAtt(txt_ATT_que_valBuffer, TXT_ATT_QUE_VAL_SIZE, confirmedAttValue);
        formatAtt(txt_ATT_set_valBuffer, TXT_ATT_SET_VAL_SIZE, editAttValue);
    }
    else
    {
        formatAtt(txt_ATT_que_valBuffer, TXT_ATT_QUE_VAL_SIZE, 0U);
        formatAtt(txt_ATT_set_valBuffer, TXT_ATT_SET_VAL_SIZE, 0U);
    }

    if (powerValueValid)
    {
        formatPower(txt_power_1Buffer, TXT_POWER_1_SIZE, power);
    }
    else
    {
        formatPower(txt_power_1Buffer, TXT_POWER_1_SIZE, 0.0f);
    }

    txt_ATT_que_val.invalidate();
    txt_ATT_set_val.invalidate();
    txt_power_1.invalidate();
}

void Set_ScreenView::refreshControls()
{
    const bool idle = settingsModeEntered && !settingsBusy;
    const bool dataReady = idle &&
                           (selectedDevice < 4U) &&
                           attValueValid &&
                           powerValueValid;

    btn_bake_s3.setTouchable(idle);
    btn_amp1.setTouchable(idle);
    btn_amp2.setTouchable(idle);
    btn_amp3.setTouchable(idle);
    btn_amp4.setTouchable(idle);

    btn_dec.setTouchable(dataReady && (editAttValue > ATT_MIN_VALUE));
    btn_inc.setTouchable(dataReady && (editAttValue < ATT_MAX_VALUE));
    btn_set.setTouchable(dataReady && (editAttValue != confirmedAttValue));

    btn_bake_s3.invalidate();
    btn_amp1.invalidate();
    btn_amp2.invalidate();
    btn_amp3.invalidate();
    btn_amp4.invalidate();
    btn_dec.invalidate();
    btn_inc.invalidate();
    btn_set.invalidate();
}

void Set_ScreenView::selectAmplifier(uint8_t deviceIndex)
{
    if ((presenter == 0) || settingsBusy || (deviceIndex >= 4U))
    {
        return;
    }

    if (presenter->selectDevice(deviceIndex))
    {
        selectedDevice = deviceIndex;
        settingsBusy = true;
        attValueValid = false;
        powerValueValid = false;
        confirmedAttValue = ATT_MIN_VALUE;
        editAttValue = ATT_MIN_VALUE;
        currentStatus = Model::SETTINGS_STATUS_READING;
        refreshDisplayedValues(0.0f);
        showStatus("Reading...", 0U, 0U, 0U);
        refreshControls();
    }
}

void Set_ScreenView::buttonCallbackHandler(const touchgfx::AbstractButtonContainer& source)
{
    if (&source == &btn_amp1)
    {
        selectAmplifier(0U);
        return;
    }
    if (&source == &btn_amp2)
    {
        selectAmplifier(1U);
        return;
    }
    if (&source == &btn_amp3)
    {
        selectAmplifier(2U);
        return;
    }
    if (&source == &btn_amp4)
    {
        selectAmplifier(3U);
        return;
    }

    if (&source == &btn_dec)
    {
        if (!settingsBusy && attValueValid && powerValueValid &&
            (editAttValue > ATT_MIN_VALUE))
        {
            editAttValue = (uint8_t)(editAttValue - ATT_STEP_VALUE);
            formatAtt(txt_ATT_set_valBuffer, TXT_ATT_SET_VAL_SIZE, editAttValue);
            txt_ATT_set_val.invalidate();
            showStatus("Ready", 0U, 120U, 0U);
            refreshControls();
        }
        return;
    }

    if (&source == &btn_inc)
    {
        if (!settingsBusy && attValueValid && powerValueValid &&
            (editAttValue < ATT_MAX_VALUE))
        {
            editAttValue = (uint8_t)(editAttValue + ATT_STEP_VALUE);
            formatAtt(txt_ATT_set_valBuffer, TXT_ATT_SET_VAL_SIZE, editAttValue);
            txt_ATT_set_val.invalidate();
            showStatus("Ready", 0U, 120U, 0U);
            refreshControls();
        }
        return;
    }

    if (&source == &btn_set)
    {
        if ((presenter != 0) && !settingsBusy &&
            (selectedDevice < 4U) &&
            attValueValid && powerValueValid &&
            (editAttValue != confirmedAttValue) &&
            presenter->setAttValue(selectedDevice, editAttValue))
        {
            settingsBusy = true;
            currentStatus = Model::SETTINGS_STATUS_SETTING;
            showStatus("Setting...", 0U, 0U, 0U);
            refreshControls();
        }
        return;
    }

    if (&source == &btn_bake_s3)
    {
        if (!settingsBusy && (presenter != 0) && presenter->exitSettingsMode())
        {
            settingsModeEntered = false;
            application().gotoscreenScreenSlideTransitionEast();
        }
    }
}

void Set_ScreenView::updateSettingsData(uint8_t newSelectedDevice,
                                        bool busy,
                                        bool attValid,
                                        bool powerValid,
                                        uint8_t attValue,
                                        float power,
                                        uint8_t status)
{
    selectedDevice = newSelectedDevice;
    settingsBusy = busy;
    attValueValid = attValid;
    powerValueValid = powerValid;
    currentStatus = status;

    if (attValueValid)
    {
        confirmedAttValue = attValue;

        /* A completed read, successful set, or failed set returns to confirmed data. */
        if ((status == Model::SETTINGS_STATUS_READY) ||
            (status == Model::SETTINGS_STATUS_SET_SUCCESS) ||
            (status == Model::SETTINGS_STATUS_NO_RESPONSE))
        {
            editAttValue = confirmedAttValue;
        }
    }
    else if (status != Model::SETTINGS_STATUS_READING)
    {
        confirmedAttValue = ATT_MIN_VALUE;
        editAttValue = ATT_MIN_VALUE;
    }

    refreshDisplayedValues(power);

    switch (status)
    {
        case Model::SETTINGS_STATUS_SELECT_AMPLIFIER:
            showStatus("Select amplifier", 0U, 0U, 0U);
            break;

        case Model::SETTINGS_STATUS_READING:
            showStatus("Reading...", 0U, 0U, 0U);
            break;

        case Model::SETTINGS_STATUS_READY:
            showStatus("Ready", 0U, 120U, 0U);
            break;

        case Model::SETTINGS_STATUS_SETTING:
            showStatus("Setting...", 0U, 0U, 0U);
            break;

        case Model::SETTINGS_STATUS_SET_SUCCESS:
            showStatus("Set success", 0U, 120U, 0U);
            break;

        case Model::SETTINGS_STATUS_NO_RESPONSE:
        default:
            showStatus("No response", 220U, 0U, 0U);
            break;
    }

    refreshControls();
}
