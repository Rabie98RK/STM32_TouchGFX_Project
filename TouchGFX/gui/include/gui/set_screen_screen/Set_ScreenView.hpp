#ifndef SET_SCREENVIEW_HPP
#define SET_SCREENVIEW_HPP

#include <gui_generated/set_screen_screen/Set_ScreenViewBase.hpp>
#include <gui/set_screen_screen/Set_ScreenPresenter.hpp>

class Set_ScreenView : public Set_ScreenViewBase
{
public:
    Set_ScreenView();
    virtual ~Set_ScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // SET_SCREENVIEW_HPP
