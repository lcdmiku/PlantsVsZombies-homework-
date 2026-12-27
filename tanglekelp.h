#ifndef TANGLEKELP_H
#define TANGLEKELP_H

#include "plant.h"

// 缠绕水草：水生一次性伏击植物，直接将靠近它的第一只水路僵尸（含潜行中的潜水僵尸）拖入水底秒杀
class TangleKelp : public Plant
{
    Q_OBJECT
    bool grabbing = false;

    static constexpr qreal GRAB_BACK_X = -40.0;
    static constexpr qreal GRAB_FRONT_X = 95.0;

public:
    explicit TangleKelp(QGraphicsObject *parent = nullptr);
    ~TangleKelp() override;

protected:
    void plantAction() override;
};

#endif // TANGLEKELP_H
