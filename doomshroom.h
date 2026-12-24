#ifndef DOOMSHROOM_H
#define DOOMSHROOM_H

#include "plant.h"

// 毁灭菇：125 阳光超大范围核爆（覆盖约 5x5 格），瞬间烧毁范围内所有僵尸并在原地留下大弹坑
class DoomShroom : public Plant
{
    Q_OBJECT
    static constexpr qreal BLAST_RADIUS_X = 330.0;
    static constexpr qreal BLAST_RADIUS_Y = 260.0;

public:
    explicit DoomShroom(QGraphicsObject *parent = nullptr);
    ~DoomShroom() override;

protected:
    void plantAction() override;
};

#endif // DOOMSHROOM_H
