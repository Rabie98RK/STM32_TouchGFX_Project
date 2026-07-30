#ifndef PASSWORD_SCREENPRESENTER_HPP
#define PASSWORD_SCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class Password_ScreenView;

class Password_ScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    Password_ScreenPresenter(Password_ScreenView& v);

    /**
     * The activate function is called automatically when this screen is "switched in"
     * (ie. made active). Initialization logic can be placed here.
     */
    virtual void activate();

    /**
     * The deactivate function is called automatically when this screen is "switched out"
     * (ie. made inactive). Teardown functionality can be placed here.
     */
    virtual void deactivate();

    bool enterSettingsMode();

    virtual ~Password_ScreenPresenter() {}

private:
    Password_ScreenPresenter();

    Password_ScreenView& view;
};

#endif // PASSWORD_SCREENPRESENTER_HPP
