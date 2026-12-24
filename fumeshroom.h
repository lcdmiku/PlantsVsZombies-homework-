#ifndef FUMESHROOM_H
#define FUMESHROOM_H

#include "plant.h"

// 大喷菇：75 阳光，中程（4 格）穿透群攻，一次喷射可同时伤害同行前方全部僵尸（穿透铁栅门）
class FumeShroom : public Plant
{
    Q_OBJECT
    static constexpr qreal FUME_RANGE_X = 350.0; // 前方约 4 格

public:
    explicit FumeShroom(QGraphicsObject *parent = nullptr);
    ~FumeShroom() override;

protected:
    void plantAction() override;
};

#endif // FUMESHROOM_H
