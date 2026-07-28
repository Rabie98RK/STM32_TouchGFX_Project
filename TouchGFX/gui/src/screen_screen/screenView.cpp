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
{
}

void screenView::setupScreen()
{
    screenViewBase::setupScreen();

    /* The protocol names remain permanently visible in the existing AMP widgets. */
    Unicode::strncpy(txtAmpRow1Buffer, "GPS", TXTAMPROW1_SIZE);
    Unicode::strncpy(txtAmpRow2Buffer, "WIFI.H", TXTAMPROW2_SIZE);
    Unicode::strncpy(txtAmpRow3Buffer, "WIFI.L", TXTAMPROW3_SIZE);
    Unicode::strncpy(txtAmpRow4Buffer, "D900", TXTAMPROW4_SIZE);
    txtAmpRow1.invalidate();
    txtAmpRow2.invalidate();
    txtAmpRow3.invalidate();
    txtAmpRow4.invalidate();

    updateRowData(1U, 0.0f, 0.0f, 0.0f, 0.0f, false);
    updateRowData(2U, 0.0f, 0.0f, 0.0f, 0.0f, false);
    updateRowData(3U, 0.0f, 0.0f, 0.0f, 0.0f, false);
    updateRowData(4U, 0.0f, 0.0f, 0.0f, 0.0f, false);
}

void screenView::tearDownScreen()
{
    screenViewBase::tearDownScreen();
}

void screenView::updateRowData(uint8_t rowNumber,
                               float frequency,
                               float power,
                               float vswr,
                               float temperature,
                               bool online)
{
    const touchgfx::colortype statusColor = online
        ? touchgfx::Color::getColorFromRGB(0, 255, 0)
        : touchgfx::Color::getColorFromRGB(255, 0, 0);
    const char* statusText = online ? "Online" : "Offline";

    switch (rowNumber)
    {
        case 1U:
            formatOneDecimal(txtFreqRow1Buffer, TXTFREQROW1_SIZE, frequency);
            formatOneDecimal(txtPowRow1Buffer, TXTPOWROW1_SIZE, power);
            formatTwoDecimals(txtVswRow1Buffer, TXTVSWROW1_SIZE, vswr);
            formatOneDecimal(txtTemRow1Buffer, TXTTEMROW1_SIZE, temperature);
            Unicode::strncpy(txtStaRow1Buffer, statusText, TXTSTAROW1_SIZE);
            txtFreqRow1.invalidate(); txtPowRow1.invalidate(); txtVswRow1.invalidate();
            txtTemRow1.invalidate(); txtStaRow1.invalidate();
            circleStatusRow1Painter.setColor(statusColor);
            circleStatusRow1.setPainter(circleStatusRow1Painter);
            circleStatusRow1.invalidate();
            break;

        case 2U:
            formatOneDecimal(txtFreqRow2Buffer, TXTFREQROW2_SIZE, frequency);
            formatOneDecimal(txtPowRow2Buffer, TXTPOWROW2_SIZE, power);
            formatTwoDecimals(txtVswRow2Buffer, TXTVSWROW2_SIZE, vswr);
            formatOneDecimal(txtTemRow2Buffer, TXTTEMROW2_SIZE, temperature);
            Unicode::strncpy(txtStaRow2Buffer, statusText, TXTSTAROW2_SIZE);
            txtFreqRow2.invalidate(); txtPowRow2.invalidate(); txtVswRow2.invalidate();
            txtTemRow2.invalidate(); txtStaRow2.invalidate();
            circleStatusRow2Painter.setColor(statusColor);
            circleStatusRow2.setPainter(circleStatusRow2Painter);
            circleStatusRow2.invalidate();
            break;

        case 3U:
            formatOneDecimal(txtFreqRow3Buffer, TXTFREQROW3_SIZE, frequency);
            formatOneDecimal(txtPowRow3Buffer, TXTPOWROW3_SIZE, power);
            formatTwoDecimals(txtVswRow3Buffer, TXTVSWROW3_SIZE, vswr);
            formatOneDecimal(txtTemRow3Buffer, TXTTEMROW3_SIZE, temperature);
            Unicode::strncpy(txtStaRow3Buffer, statusText, TXTSTAROW3_SIZE);
            txtFreqRow3.invalidate(); txtPowRow3.invalidate(); txtVswRow3.invalidate();
            txtTemRow3.invalidate(); txtStaRow3.invalidate();
            circleStatusRow3Painter.setColor(statusColor);
            circleStatusRow3.setPainter(circleStatusRow3Painter);
            circleStatusRow3.invalidate();
            break;

        case 4U:
            formatOneDecimal(txtFreqRow4Buffer, TXTFREQROW4_SIZE, frequency);
            formatOneDecimal(txtPowRow4Buffer, TXTPOWROW4_SIZE, power);
            formatTwoDecimals(txtVswRow4Buffer, TXTVSWROW4_SIZE, vswr);
            formatOneDecimal(txtTemRow4Buffer, TXTTEMROW4_SIZE, temperature);
            Unicode::strncpy(txtStaRow4Buffer, statusText, TXTSTAROW4_SIZE);
            txtFreqRow4.invalidate(); txtPowRow4.invalidate(); txtVswRow4.invalidate();
            txtTemRow4.invalidate(); txtStaRow4.invalidate();
            circleStatusRow4Painter.setColor(statusColor);
            circleStatusRow4.setPainter(circleStatusRow4Painter);
            circleStatusRow4.invalidate();
            break;

        default:
            break;
    }
}
