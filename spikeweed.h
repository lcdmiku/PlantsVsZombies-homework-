#ifndef SPIKEWEED_H
#define SPIKEWEED_H

#include "plant.h"

// 地刺：平铺在草坪表面，不会被僵尸啃咬；持续扎伤路过的僵尸，并可扎爆冰车轮胎
class Spikeweed : public Plant
{
    Q_OBJECT
    int attackCooldownMs = 0;

    static constexpr qreal DRAW_OFFSET_Y = 24.0;
    static constexpr qreal ZOMBIE_FOOT_OFFSET_X = 22.0; // 僵尸脚底相对中心偏右 ~22px
    static constexpr qreal ZOMBIE_ROW_OFFSET_Y = 32.0;  // 僵尸中心相对行中心偏上 32px
    static constexpr qreal SPIKE_RADIUS_X = 38.0;       // 严格限制在当前格宽(81px)内，不越界打下一格
    static constexpr int SPIKE_DAMAGE = 20;
    static constexpr int SPIKE_INTERVAL_MS = 700;
    static constexpr int DETECT_TICK_MS = 100;

public:
    explicit Spikeweed(QGraphicsObject *parent = nullptr);
    ~Spikeweed() override;

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    bool isWalkThrough() const override { return true; }

protected:
    void plantAction() override;
};

#endif // SPIKEWEED_H
