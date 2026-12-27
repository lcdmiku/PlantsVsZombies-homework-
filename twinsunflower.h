#ifndef TWINSUNFLOWER_H
#define TWINSUNFLOWER_H

#include "plant.h"

// 双子向日葵：每次产出两颗 25 阳光，提供双倍经济增速
class TwinSunflower : public Plant
{
    Q_OBJECT
    int sunlightInterval;

public:
    explicit TwinSunflower(QGraphicsObject *parent = nullptr);
    ~TwinSunflower() override;

signals:
    void sunlightProduce(SunLight *sunlight);

protected:
    void plantAction() override;
};

#endif // TWINSUNFLOWER_H
