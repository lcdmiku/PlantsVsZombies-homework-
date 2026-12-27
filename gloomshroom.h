#ifndef GLOOMSHROOM_H
#define GLOOMSHROOM_H

#include "plant.h"

// 忧郁菇（曾哥）：以自身为中心对周围 3x3 九宫格释放八方向四连穿透毒雾
class GloomShroom : public Plant
{
    Q_OBJECT
    static constexpr qreal RANGE_X = 135.0; // 左右各约 1.5 格（覆盖 3x3 九宫格）
    static constexpr qreal RANGE_Y = 145.0; // 上下各 1 行
    static constexpr int PULSE_DAMAGE = 20; // 单轮 4 次共 80 点穿透伤害

public:
    explicit GloomShroom(QGraphicsObject *parent = nullptr);
    ~GloomShroom() override;

protected:
    void plantAction() override;

private:
    void damageRing();
};

#endif // GLOOMSHROOM_H
