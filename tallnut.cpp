#include "tallnut.h"

TallNut::TallNut(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/TallNut/TallNut.gif", 1000)
{
}

QRectF TallNut::boundingRect() const
{
    return QRectF(-42.0, -60.0 + DRAW_OFFSET_Y, 84.0, 120.0);
}

void TallNut::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->save();
    painter->translate(0.0, DRAW_OFFSET_Y);
    Plant::paint(painter, option, widget);
    painter->restore();
}

void TallNut::setCurrentGif()
{
    const double rate = static_cast<double>(currentHp) / getMaxHp();
    if (rate < 0.33) {
        CurrentGif = ":/res/GameRes/images/Plants/TallNut/TallnutCracked2.gif";
    } else if (rate < 0.66) {
        CurrentGif = ":/res/GameRes/images/Plants/TallNut/TallnutCracked1.gif";
    } else {
        CurrentGif = ":/res/GameRes/images/Plants/TallNut/TallNut.gif";
    }
}

void TallNut::plantAction()
{
}

TallNut::~TallNut()
{
}
