#include <gui/screen_screen/screenView.hpp>
#include <utility>
#include <touchgfx/Color.hpp>

screenView::screenView()
{
}

void screenView::setupScreen()
{
    screenViewBase::setupScreen();

    // Row 1
    Unicode::snprintf(txtAmpRow1Buffer,  TXTAMPROW1_SIZE,  "AMP_1");
    Unicode::snprintf(txtFreqRow1Buffer, TXTFREQROW1_SIZE, "0.0");
    Unicode::snprintf(txtPowRow1Buffer,  TXTPOWROW1_SIZE,  "0.0");
    Unicode::snprintf(txtVswRow1Buffer,  TXTVSWROW1_SIZE,  "0.00");
    Unicode::snprintf(txtTemRow1Buffer,  TXTTEMROW1_SIZE,  "0.0");
    Unicode::snprintf(txtStaRow1Buffer,  TXTSTAROW1_SIZE,  "Stop");
    txtAmpRow1.invalidate(); txtFreqRow1.invalidate();
    txtPowRow1.invalidate(); txtVswRow1.invalidate();
    txtTemRow1.invalidate(); txtStaRow1.invalidate();

    // Row 2
    Unicode::snprintf(txtAmpRow2Buffer,  TXTAMPROW2_SIZE,  "AMP_2");
    Unicode::snprintf(txtFreqRow2Buffer, TXTFREQROW2_SIZE, "0.0");
    Unicode::snprintf(txtPowRow2Buffer,  TXTPOWROW2_SIZE,  "0.0");
    Unicode::snprintf(txtVswRow2Buffer,  TXTVSWROW2_SIZE,  "0.00");
    Unicode::snprintf(txtTemRow2Buffer,  TXTTEMROW2_SIZE,  "0.0");
    Unicode::snprintf(txtStaRow2Buffer,  TXTSTAROW2_SIZE,  "Stop");
    txtAmpRow2.invalidate(); txtFreqRow2.invalidate();
    txtPowRow2.invalidate(); txtVswRow2.invalidate();
    txtTemRow2.invalidate(); txtStaRow2.invalidate();

    // Row 3
    Unicode::snprintf(txtAmpRow3Buffer,  TXTAMPROW3_SIZE,  "AMP_3");
    Unicode::snprintf(txtFreqRow3Buffer, TXTFREQROW3_SIZE, "0.0");
    Unicode::snprintf(txtPowRow3Buffer,  TXTPOWROW3_SIZE,  "0.0");
    Unicode::snprintf(txtVswRow3Buffer,  TXTVSWROW3_SIZE,  "0.00");
    Unicode::snprintf(txtTemRow3Buffer,  TXTTEMROW3_SIZE,  "0.0");
    Unicode::snprintf(txtStaRow3Buffer,  TXTSTAROW3_SIZE,  "Stop");
    txtAmpRow3.invalidate(); txtFreqRow3.invalidate();
    txtPowRow3.invalidate(); txtVswRow3.invalidate();
    txtTemRow3.invalidate(); txtStaRow3.invalidate();

    // Row 4
    Unicode::snprintf(txtAmpRow4Buffer,  TXTAMPROW4_SIZE,  "AMP_4");
    Unicode::snprintf(txtFreqRow4Buffer, TXTFREQROW4_SIZE, "0.0");
    Unicode::snprintf(txtPowRow4Buffer,  TXTPOWROW4_SIZE,  "0.0");
    Unicode::snprintf(txtVswRow4Buffer,  TXTVSWROW4_SIZE,  "0.0");
    Unicode::snprintf(txtTemRow4Buffer,  TXTTEMROW4_SIZE,  "0.0");
    Unicode::snprintf(txtStaRow4Buffer,  TXTSTAROW4_SIZE,  "Stop");
    txtAmpRow4.invalidate(); txtFreqRow4.invalidate();
    txtPowRow4.invalidate(); txtVswRow4.invalidate();
    txtTemRow4.invalidate(); txtStaRow4.invalidate();
}

void screenView::tearDownScreen()
{
    screenViewBase::tearDownScreen();
}

void screenView::updateRowData(uint8_t rowNumber, float amp, float freq, float pow, float vswr, float temp, int status)
{
    // 1. تفكيك الأرقام العشرية
    auto getSplit = [](float val, int decimals) {
        int intPart = (int)val;
        int multiplier = (decimals == 2) ? 100 : 10;
        int fracPart = (int)((val - intPart) * multiplier);
        if (fracPart < 0) fracPart = -fracPart;
        return std::make_pair(intPart, fracPart);
    };

    auto pAmp = getSplit(amp, 1);
    auto pFreq = getSplit(freq, 1);
    auto pPow = getSplit(pow, 1);
    auto pVswr = getSplit(vswr, 2);
    auto pTemp = getSplit(temp, 1);

    // 2. اختيار اللون بناءً على الحالة
    touchgfx::colortype statusColor;
    switch (status)
    {
        case 0: // Stop
            statusColor = touchgfx::Color::getColorFromRGB(255, 0, 0);    // أحمر 🔴
            break;
        case 1: // Run
            statusColor = touchgfx::Color::getColorFromRGB(0, 255, 0);    // أخضر 🟢
            break;
        case 2: // Error
            statusColor = touchgfx::Color::getColorFromRGB(255, 215, 0);  // أصفر 🟡
            break;
        default:
            statusColor = touchgfx::Color::getColorFromRGB(255, 255, 255); // أبيض ⚪
            break;
    }

    // 3. تحديث البيانات والدوائر لكل سطر
    switch (rowNumber)
    {
        case 1:
            Unicode::snprintf(txtAmpRow1Buffer, TXTAMPROW1_SIZE, "%d.%d", pAmp.first, pAmp.second);
            txtAmpRow1.invalidate();
            Unicode::snprintf(txtFreqRow1Buffer, TXTFREQROW1_SIZE, "%d.%d", pFreq.first, pFreq.second);
            txtFreqRow1.invalidate();
            Unicode::snprintf(txtPowRow1Buffer, TXTPOWROW1_SIZE, "%d.%d", pPow.first, pPow.second);
            txtPowRow1.invalidate();
            Unicode::snprintf(txtVswRow1Buffer, TXTVSWROW1_SIZE, "%d.%02d", pVswr.first, pVswr.second);
            txtVswRow1.invalidate();
            Unicode::snprintf(txtTemRow1Buffer, TXTTEMROW1_SIZE, "%d.%d", pTemp.first, pTemp.second);
            txtTemRow1.invalidate();
            Unicode::snprintf(txtStaRow1Buffer, TXTSTAROW1_SIZE, "%d", status);
            txtStaRow1.invalidate();

            // تحديث وتأكيد ربط اللون للدائرة الأولى
            circleStatusRow1Painter.setColor(statusColor);
            circleStatusRow1.setPainter(circleStatusRow1Painter); // <-- خطوة التحديث الإجبارية
            circleStatusRow1.invalidate();
            break;

        case 2:
            Unicode::snprintf(txtAmpRow2Buffer, TXTAMPROW2_SIZE, "%d.%d", pAmp.first, pAmp.second);
            txtAmpRow2.invalidate();
            Unicode::snprintf(txtFreqRow2Buffer, TXTFREQROW2_SIZE, "%d.%d", pFreq.first, pFreq.second);
            txtFreqRow2.invalidate();
            Unicode::snprintf(txtPowRow2Buffer, TXTPOWROW2_SIZE, "%d.%d", pPow.first, pPow.second);
            txtPowRow2.invalidate();
            Unicode::snprintf(txtVswRow2Buffer, TXTVSWROW2_SIZE, "%d.%02d", pVswr.first, pVswr.second);
            txtVswRow2.invalidate();
            Unicode::snprintf(txtTemRow2Buffer, TXTTEMROW2_SIZE, "%d.%d", pTemp.first, pTemp.second);
            txtTemRow2.invalidate();
            Unicode::snprintf(txtStaRow2Buffer, TXTSTAROW2_SIZE, "%d", status);
            txtStaRow2.invalidate();

            // تحديث وتأكيد ربط اللون للدائرة الثانية
            circleStatusRow2Painter.setColor(statusColor);
            circleStatusRow2.setPainter(circleStatusRow2Painter);
            circleStatusRow2.invalidate();
            break;

        case 3:
            Unicode::snprintf(txtAmpRow3Buffer, TXTAMPROW3_SIZE, "%d.%d", pAmp.first, pAmp.second);
            txtAmpRow3.invalidate();
            Unicode::snprintf(txtFreqRow3Buffer, TXTFREQROW3_SIZE, "%d.%d", pFreq.first, pFreq.second);
            txtFreqRow3.invalidate();
            Unicode::snprintf(txtPowRow3Buffer, TXTPOWROW3_SIZE, "%d.%d", pPow.first, pPow.second);
            txtPowRow3.invalidate();
            Unicode::snprintf(txtVswRow3Buffer, TXTVSWROW3_SIZE, "%d.%02d", pVswr.first, pVswr.second);
            txtVswRow3.invalidate();
            Unicode::snprintf(txtTemRow3Buffer, TXTTEMROW3_SIZE, "%d.%d", pTemp.first, pTemp.second);
            txtTemRow3.invalidate();
            Unicode::snprintf(txtStaRow3Buffer, TXTSTAROW3_SIZE, "%d", status);
            txtStaRow3.invalidate();

            // تحديث وتأكيد ربط اللون للدائرة الثالثة
            circleStatusRow3Painter.setColor(statusColor);
            circleStatusRow3.setPainter(circleStatusRow3Painter);
            circleStatusRow3.invalidate();
            break;

        case 4:
            Unicode::snprintf(txtAmpRow4Buffer, TXTAMPROW4_SIZE, "%d.%d", pAmp.first, pAmp.second);
            txtAmpRow4.invalidate();
            Unicode::snprintf(txtFreqRow4Buffer, TXTFREQROW4_SIZE, "%d.%d", pFreq.first, pFreq.second);
            txtFreqRow4.invalidate();
            Unicode::snprintf(txtPowRow4Buffer, TXTPOWROW4_SIZE, "%d.%d", pPow.first, pPow.second);
            txtPowRow4.invalidate();
            Unicode::snprintf(txtVswRow4Buffer, TXTVSWROW4_SIZE, "%d.%02d", pVswr.first, pVswr.second);
            txtVswRow4.invalidate();
            Unicode::snprintf(txtTemRow4Buffer, TXTTEMROW4_SIZE, "%d.%d", pTemp.first, pTemp.second);
            txtTemRow4.invalidate();
            Unicode::snprintf(txtStaRow4Buffer, TXTSTAROW4_SIZE, "%d", status);
            txtStaRow4.invalidate();

            // تحديث وتأكيد ربط اللون للدائرة الرابعة
            circleStatusRow4Painter.setColor(statusColor);
            circleStatusRow4.setPainter(circleStatusRow4Painter);
            circleStatusRow4.invalidate();
            break;

        default:
            break;
    }
}
