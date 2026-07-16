#ifndef MODEL_HPP
#define MODEL_HPP

class ModelListener;



// هيكل تنظيمي يجمع كل متغيرات الآلة الواحدة
struct MachineData {
    float amp;
    float freq;
    float power;
    float vswr;
    float temp;
    int status;
};

class Model
{
public:
    Model();

    void bind(ModelListener* listener)
    {
    	modelListener = listener;
    }

    void tick();

    // مصفوفة تمثل الآلات الأربعة (كل عنصر يمثل سطر في الشاشة)
    MachineData machines[4];
    bool dataReceived[4];

protected:
    ModelListener* modelListener;
};

#endif // MODEL_HPP
