#ifndef REPEATER_H
#define REPEATER_H

#include "plant.h"

// 双发射手：每次索敌连射两颗豌豆（间隔 220ms），一格提供双倍火力
class Repeater : public Plant
{
    Q_OBJECT
    int bulletHz;
    void fireOnePea();

public:
    explicit Repeater(QGraphicsObject *parent = nullptr);
    ~Repeater() override;

protected:
    void plantAction() override;
};

#endif // REPEATER_H
