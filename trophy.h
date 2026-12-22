#ifndef TROPHY_H
#define TROPHY_H

#include "myobj.h"
#include <QGraphicsSceneMouseEvent>
#include <QPixmap>

class Trophy : public MyObject
{
    Q_OBJECT
    QPixmap pixmap;
    QString rewardName;
    QString rewardDesc;
    bool isCardReward = false;
    bool isClicked = false;

    void showAwardScreen();

public:
    explicit Trophy(QGraphicsObject *parent = nullptr,
                    const QString &plantImg = QString(),
                    const QString &plantName = QString(),
                    const QString &plantDesc = QString(),
                    int plantCost = 0);
    ~Trophy() override;

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

signals:
    void victoryAnimationFinished();
};

#endif // TROPHY_H
