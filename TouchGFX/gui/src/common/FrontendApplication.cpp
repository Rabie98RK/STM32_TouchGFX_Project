#include <gui/common/FrontendApplication.hpp>
#include <gui/common/FrontendHeap.hpp>
#include <gui/set_screen_screen/Set_ScreenView.hpp>
#include <gui/set_screen_screen/Set_ScreenPresenter.hpp>
#include <touchgfx/transitions/NoTransition.hpp>

FrontendApplication::FrontendApplication(Model& m, FrontendHeap& heap)
    : FrontendApplicationBase(m, heap),
      setScreenTransitionCallback(this, &FrontendApplication::gotoSet_ScreenScreenNoTransitionImpl)
{

}

void FrontendApplication::gotoSet_ScreenScreenNoTransition()
{
    pendingScreenTransitionCallback = &setScreenTransitionCallback;
}

void FrontendApplication::gotoSet_ScreenScreenNoTransitionImpl()
{
    touchgfx::makeTransition<Set_ScreenView, Set_ScreenPresenter, touchgfx::NoTransition, Model>(
        &currentScreen, &currentPresenter, frontendHeap, &currentTransition, &model);
}
