#ifndef SUNLIGHT_H
#define SUNLIGHT_H

#include <QGraphicsObject>
#include <QPainter>
#include <QRandomGenerator>
#include <QPropertyAnimation>
#include <QTimer>
#include <memory>
#include "myobj.h"

class SunLight : public QGraphicsObject
{
    Q_OBJECT
    std::shared_ptr<const GifFrames> frames;
    int frameIdx = 0;
    QTimer *frameTimer = nullptr;
    QTimer *timer = nullptr; // 阳光存在时间
    QSize drawSize;
    bool isCollected = false;
    int sunlightValue = 0;
    QPointF sunlightTroughPos;
    bool clickable = true;
    void initSharedFrames(const QSize &size);

public:
    explicit SunLight();
    explicit SunLight(int sunlightVal);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    ~SunLight();
    void beCollected();
    void setClickable(bool isClickable) { clickable = isClickable; }
    void setsunlightTroughPos(QPointF pos) { sunlightTroughPos = pos; }

signals:
    void sunlightCollected(int sunlightValue);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;
};

#endif // SUNLIGHT_H
