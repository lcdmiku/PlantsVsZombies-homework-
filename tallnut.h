#ifndef TALLNUT_H
#define TALLNUT_H

#include "plant.h"

// 高坚果：拥有两倍于坚果墙的超高生命值与三阶段破损外观的重型壁垒植物
class TallNut : public Plant
{
    Q_OBJECT
    static constexpr qreal DRAW_OFFSET_Y = -18.0;

public:
    explicit TallNut(QGraphicsObject *parent = nullptr);
    ~TallNut() override;

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    void plantAction() override;
    void setCurrentGif() override;
};

#endif // TALLNUT_H
