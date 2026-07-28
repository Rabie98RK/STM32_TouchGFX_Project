#ifndef SCREENPRESENTER_HPP
#define SCREENPRESENTER_HPP

#include <gui/model/ModelListener.hpp>
#include <mvp/Presenter.hpp>
#include <stdint.h> // 🟢 تم إضافة المكتبة هنا أيضاً

using namespace touchgfx;

class screenView; // Forward declaration

class screenPresenter : public Presenter, public ModelListener
{
public:
    screenPresenter(screenView& v);

    virtual void activate();
    virtual void deactivate();

    // 🟢 هذه الدالة ستقوم الآن بوراثة دورها بشكل صحيح من ModelListener
    virtual void onDataReceived(uint8_t row,
                                float frequency,
                                float power,
                                float vswr,
                                float temperature,
                                bool online);

private:
    screenPresenter();
    screenView& view;
};

#endif // SCREENPRESENTER_HPP
