#ifndef STARFRUIT_H
#define STARFRUIT_H

#include "plant.h"

// 杨桃：向正上、正下、正左、右上、右下五个方向同时发射小星星
class Starfruit : public Plant
{
    Q_OBJECT

public:
    explicit Starfruit(QGraphicsObject *parent = nullptr);
    ~Starfruit() override;

protected:
    void plantAction() override;
};

#endif // STARFRUIT_H
