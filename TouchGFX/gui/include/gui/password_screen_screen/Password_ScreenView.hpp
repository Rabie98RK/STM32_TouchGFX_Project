#ifndef PASSWORD_SCREENVIEW_HPP
#define PASSWORD_SCREENVIEW_HPP

#include <gui_generated/password_screen_screen/Password_ScreenViewBase.hpp>
#include <gui/password_screen_screen/Password_ScreenPresenter.hpp>

class Password_ScreenView : public Password_ScreenViewBase
{
public:
    Password_ScreenView();
    virtual ~Password_ScreenView() {}
    virtual void setupScreen();
    virtual void tearDownScreen();
protected:
};

#endif // PASSWORD_SCREENVIEW_HPP
