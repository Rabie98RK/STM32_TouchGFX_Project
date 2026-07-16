#ifndef SET_SCREENPRESENTER_HPP
#define SET_SCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>

using namespace touchgfx;

class Set_ScreenView;

class Set_ScreenPresenter : public touchgfx::Presenter, public ModelListener
{
public:
    Set_ScreenPresenter(Set_ScreenView& v);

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

    virtual ~Set_ScreenPresenter() {}

private:
    Set_ScreenPresenter();

    Set_ScreenView& view;
};

#endif // SET_SCREENPRESENTER_HPP
