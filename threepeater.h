#ifndef THREEPEATER_H
#define THREEPEATER_H

#include "plant.h"

// 三线射手：同时侦测自身及上下相邻共三条行，任意一路有僵尸即同时向有效行发射豌豆
class Threepeater : public Plant
{
    Q_OBJECT

public:
    explicit Threepeater(QGraphicsObject *parent = nullptr);
    ~Threepeater() override;

protected:
    void plantAction() override;
};

#endif // THREEPEATER_H
