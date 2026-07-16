#ifndef FRONTENDAPPLICATION_HPP
#define FRONTENDAPPLICATION_HPP

#include <gui_generated/common/FrontendApplicationBase.hpp>
#include <gui/model/Model.hpp> // <--- هذا هو السطر الذهبي الناقص!

class FrontendHeap;
using namespace touchgfx;

class FrontendApplication : public FrontendApplicationBase
{
public:
    FrontendApplication(Model& m, FrontendHeap& heap);

    virtual ~FrontendApplication() { }

    void gotoSet_ScreenScreenNoTransition();

    virtual void handleTickEvent()
    {
        model.tick();
        FrontendApplicationBase::handleTickEvent();
    }

private:
    void gotoSet_ScreenScreenNoTransitionImpl();
    touchgfx::Callback<FrontendApplication> setScreenTransitionCallback;
};

#endif // FRONTENDAPPLICATION_HPP
