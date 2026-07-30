#include <gui/password_screen_screen/Password_ScreenView.hpp>
#include <touchgfx/Color.hpp>
#include <texts/TextKeysAndLanguages.hpp>

Password_ScreenView::Password_ScreenView()
    : passwordLength(0)
{
    passwordBuffer[0] = 0;
    statusBuffer[0] = 0;

}

void Password_ScreenView::setupScreen()
{
    Password_ScreenViewBase::setupScreen();

    statusText.setPosition(22, 225, 360, 45);
    statusText.setTypedText(touchgfx::TypedText(T___SINGLEUSE_QP3F));
    statusText.setWildcard(statusBuffer);
    statusText.setColor(touchgfx::Color::getColorFromRGB(0, 0, 0));
    add(statusText);

    refreshPasswordText();
}

void Password_ScreenView::tearDownScreen()
{
    Password_ScreenViewBase::tearDownScreen();
}

void Password_ScreenView::appendDigit(touchgfx::Unicode::UnicodeChar digit)
{
    if (passwordLength < PASSWORD_MAX_LENGTH)
    {
        passwordBuffer[passwordLength++] = digit;
        passwordBuffer[passwordLength] = 0;
        refreshPasswordText();
    }
}

void Password_ScreenView::refreshPasswordText()
{
    txt_Password.setWildcard(passwordBuffer);
    txt_Password.invalidate();
}

void Password_ScreenView::showStatus(const char* message, uint8_t red, uint8_t green, uint8_t blue)
{
    uint8_t i = 0;
    while (message[i] != 0 && i < sizeof(statusBuffer) / sizeof(statusBuffer[0]) - 1)
    {
        statusBuffer[i] = message[i];
        i++;
    }
    statusBuffer[i] = 0;

    statusText.setColor(touchgfx::Color::getColorFromRGB(red, green, blue));
    statusText.invalidate();
}

bool Password_ScreenView::isPasswordCorrect() const
{
    // Change these digits whenever you want to use a different password.
    static const touchgfx::Unicode::UnicodeChar correctPassword[] = { '1', '2', '3', '4', '5', 0 };

    uint8_t i = 0;
    while (correctPassword[i] != 0)
    {
        if (i >= passwordLength || passwordBuffer[i] != correctPassword[i])
        {
            return false;
        }
        i++;
    }

    return passwordLength == i;
}

void Password_ScreenView::fun_btn_0() { appendDigit('0'); }
void Password_ScreenView::fun_btn_1() { appendDigit('1'); }
void Password_ScreenView::fun_btn_2() { appendDigit('2'); }
void Password_ScreenView::fun_btn_3() { appendDigit('3'); }
void Password_ScreenView::fun_btn_4() { appendDigit('4'); }
void Password_ScreenView::fun_btn_5() { appendDigit('5'); }
void Password_ScreenView::fun_btn_6() { appendDigit('6'); }
void Password_ScreenView::fun_btn_7() { appendDigit('7'); }
void Password_ScreenView::fun_btn_8() { appendDigit('8'); }
void Password_ScreenView::fun_btn_9() { appendDigit('9'); }

void Password_ScreenView::fun_btn_delet()
{
    if (passwordLength > 0)
    {
        passwordBuffer[--passwordLength] = 0;
        refreshPasswordText();
    }
}

void Password_ScreenView::fun_btn_ok()
{
    const bool passwordCorrect = isPasswordCorrect();

    passwordLength = 0;
    passwordBuffer[0] = 0;
    refreshPasswordText();

    if (passwordCorrect)
    {
        if ((presenter != 0) && presenter->enterSettingsMode())
        {
            showStatus("Password correct", 0, 130, 0);
            application().gotoSet_ScreenScreenNoTransition();
        }
        else
        {
            showStatus("No response", 200, 0, 0);
        }
    }
    else
    {
        showStatus("Wrong password", 200, 0, 0);
    }
}
