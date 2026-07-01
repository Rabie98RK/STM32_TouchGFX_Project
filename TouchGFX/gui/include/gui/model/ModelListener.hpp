#ifndef MODELLISTENER_HPP
#define MODELLISTENER_HPP

#include <gui/model/Model.hpp>
#include <stdint.h> // 🟢 تم إضافة المكتبة لحل مشكلة uint8_t

class ModelListener
{
public:
    ModelListener() : model(0) {}
    virtual ~ModelListener() {}

    void bind(Model* m)
    {
        model = m;
    }

    // 🟢 تعريف الدالة هنا كواجهة فارغة ليتمكن الـ Model من رؤيتها واستدعائها
    virtual void onDataReceived(uint8_t row, float amp, float freq, float pow, float vswr, float temp, int status) {}

protected:
    Model* model;
};

#endif // MODELLISTENER_HPP
