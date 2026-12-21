#ifndef FLAGMETER_H
#define FLAGMETER_H

#include <QGraphicsItemGroup>
#include <QGraphicsPixmapItem>
#include <QGraphicsSimpleTextItem>
#include "gameleveldata.h"

class FlagMeter : public QGraphicsItemGroup
{
public:
    explicit FlagMeter(GameLevelData* data);
    void updateProgress(int currentMoment);
    void showMeter();

private:
    GameLevelData* levelData;
    QGraphicsPixmapItem* progressBar;
    QGraphicsPixmapItem* progressFullBar; // 原版带光泽纹理的进度条
    QGraphicsPixmapItem* progressTitle;   // 原版“关卡进程”小标牌
    QGraphicsPixmapItem* zombieHead;
    QGraphicsSimpleTextItem* levelLabel;  // 右下角关卡名称角标
    QPixmap fullBarPixmap;
    QList<QGraphicsPixmapItem*> flags;

    int totalDuration;
    qreal barWidth;
};

#endif // FLAGMETER_H
