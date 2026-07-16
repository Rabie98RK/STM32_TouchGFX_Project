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

    virtual void fun_btn_0();
    virtual void fun_btn_1();
    virtual void fun_btn_2();
    virtual void fun_btn_3();
    virtual void fun_btn_4();
    virtual void fun_btn_5();
    virtual void fun_btn_6();
    virtual void fun_btn_7();
    virtual void fun_btn_8();
    virtual void fun_btn_9();
    virtual void fun_btn_delet();
    virtual void fun_btn_ok();
protected:
    static const uint8_t PASSWORD_MAX_LENGTH = 8;
    touchgfx::Unicode::UnicodeChar passwordBuffer[PASSWORD_MAX_LENGTH + 1];
    touchgfx::Unicode::UnicodeChar statusBuffer[20];
    uint8_t passwordLength;
    touchgfx::TextAreaWithOneWildcard statusText;

    void appendDigit(touchgfx::Unicode::UnicodeChar digit);
    void refreshPasswordText();
    void showStatus(const char* message, uint8_t red, uint8_t green, uint8_t blue);
    bool isPasswordCorrect() const;
};

#endif // PASSWORD_SCREENVIEW_HPP
