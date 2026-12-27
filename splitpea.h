#ifndef SPLITPEA_H
#define SPLITPEA_H

#include "plant.h"

// 裂荚射手：前方有僵尸时向前发射 1 颗豌豆，后方有僵尸时向后连发 2 颗豌豆（前后可同时触发）
class SplitPea : public Plant
{
    Q_OBJECT

public:
    explicit SplitPea(QGraphicsObject *parent = nullptr);
    ~SplitPea() override;

protected:
    void plantAction() override;

private:
    void fireForward();
    void fireBackward();
};

#endif // SPLITPEA_H
