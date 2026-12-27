#ifndef SEASHROOM_H
#define SEASHROOM_H

#include "plant.h"

// 海蘑菇：0 阳光纯水生植物，发射约 3 格短程紫色孢子，暗夜泳池开局免费守水路神器
class SeaShroom : public Plant
{
    Q_OBJECT
    static constexpr qreal SHORT_RANGE_X = 260.0;

public:
    explicit SeaShroom(QGraphicsObject *parent = nullptr);
    ~SeaShroom() override;

protected:
    void plantAction() override;
};

#endif // SEASHROOM_H
