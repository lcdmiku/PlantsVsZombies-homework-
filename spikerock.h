#ifndef SPIKEROCK_H
#define SPIKEROCK_H

#include "plant.h"

// 地刺王：免疫啃咬，造成两倍于普通地刺的脚底穿透伤害，并可抵御 3 次冰车碾压
class Spikerock : public Plant
{
    Q_OBJECT
    int durability = 3;
    int attackCooldownMs = 0;

    static constexpr qreal DRAW_OFFSET_Y = 20.0;
    static constexpr qreal ZOMBIE_FOOT_OFFSET_X = 22.0;
    static constexpr qreal ZOMBIE_ROW_OFFSET_Y = 32.0;
    static constexpr qreal SPIKE_RADIUS_X = 38.0;
    static constexpr int SPIKE_DAMAGE = 40;
    static constexpr int SPIKE_INTERVAL_MS = 700;
    static constexpr int DETECT_TICK_MS = 100;

public:
    explicit Spikerock(QGraphicsObject *parent = nullptr);
    ~Spikerock() override;

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    bool isWalkThrough() const override { return true; }

protected:
    void plantAction() override;
    void setCurrentGif() override;
};

#endif // SPIKEROCK_H
