#include <gui/password_screen_screen/Password_ScreenView.hpp>
#include <gui/password_screen_screen/Password_ScreenPresenter.hpp>

Password_ScreenPresenter::Password_ScreenPresenter(Password_ScreenView& v)
    : view(v)
{

}

void Password_ScreenPresenter::activate()
{

}

void Password_ScreenPresenter::deactivate()
{

}


bool Password_ScreenPresenter::enterSettingsMode()
{
    return model->enterSettingsMode();
}
