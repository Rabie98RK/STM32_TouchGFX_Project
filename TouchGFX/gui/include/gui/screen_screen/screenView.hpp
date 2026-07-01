#ifndef SCREENVIEW_HPP
#define SCREENVIEW_HPP

#include <gui_generated/screen_screen/screenViewBase.hpp>

class screenView : public screenViewBase
{
public:
    screenView();
    virtual ~screenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();

    // دالة تحديث البيانات الخاصة بنا
    void updateRowData(uint8_t rowNumber, float amp, float freq, float pow, float vswr, float temp, int status);

protected:
};

#endif // SCREENVIEW_HPP
