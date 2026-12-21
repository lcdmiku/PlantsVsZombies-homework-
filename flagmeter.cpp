#include "flagmeter.h"
#include <QDebug>
#include <QGraphicsDropShadowEffect>

FlagMeter::FlagMeter(GameLevelData* data)
    : levelData(data), totalDuration(0)
{
    QPixmap barPixmap(":/res/GameRes/images/interface/FlagMeterEmpty.png");
    fullBarPixmap.load(":/res/GameRes/images/interface/FlagMeterFull.png");
    QPixmap headPixmap(":/res/GameRes/images/interface/FlagMeterParts1.png");
    QPixmap flagPixmap(":/res/GameRes/images/interface/FlagMeterParts2.png");
    QPixmap titlePixmap(":/res/GameRes/images/interface/FlagMeterLevelProgress.png");

    if (barPixmap.isNull()) qDebug() << "Failed to load FlagMeterEmpty.png";
    if (fullBarPixmap.isNull()) qDebug() << "Failed to load FlagMeterFull.png";

    // 空槽底图
    progressBar = new QGraphicsPixmapItem(barPixmap);
    addToGroup(progressBar);
    barWidth = barPixmap.width();

    // 填充纹理条（初始宽度 0，随时间从右向左展开）
    progressFullBar = new QGraphicsPixmapItem();
    progressFullBar->setPos(barWidth, 0);
    progressFullBar->setZValue(1);
    addToGroup(progressFullBar);

    // 底部“关卡进程”标牌
    progressTitle = new QGraphicsPixmapItem(titlePixmap);
    progressTitle->setPos((barWidth - titlePixmap.width()) / 2.0, barPixmap.height() - 4);
    progressTitle->setZValue(2);
    addToGroup(progressTitle);

    // 计算总时长与大波旗帜位置
    if (levelData) {
        for (int duration : levelData->waveDuration) {
            totalDuration += duration;
        }
        int currentDuration = 0;
        for (int i = 0; i <= levelData->waveNum; ++i) {
            if (levelData->largeWaveFlag.contains(i)) {
                double ratio = totalDuration > 0 ? (double)currentDuration / totalDuration : 0.0;
                double x = barWidth * (1.0 - ratio);
                QGraphicsPixmapItem* flag = new QGraphicsPixmapItem(flagPixmap);
                flag->setPos(x - flagPixmap.width() / 2.0, -flagPixmap.height() / 2.0 + 4);
                flag->setZValue(3);
                addToGroup(flag);
                flags.append(flag);
            }
            if (i < levelData->waveDuration.size()) {
                currentDuration += levelData->waveDuration[i];
            }
        }
    }

    // 僵尸头游标
    zombieHead = new QGraphicsPixmapItem(headPixmap);
    zombieHead->setPos(barWidth - headPixmap.width() / 2.0, -headPixmap.height() / 2.0 + 8);
    zombieHead->setZValue(4);
    addToGroup(zombieHead);

    // 左侧关卡名称角标（如“关卡 1-1”）
    QString lvlName = levelData ? (levelData->cName.isEmpty() ? levelData->eName : levelData->cName) : "";
    lvlName.replace("Level ", "", Qt::CaseInsensitive);
    QString titleText = lvlName.isEmpty() ? "" : QString("关卡 %1").arg(lvlName);
    levelLabel = new QGraphicsSimpleTextItem(titleText);
    levelLabel->setFont(QFont("Microsoft YaHei", 11, QFont::Bold));
    levelLabel->setBrush(QColor(255, 232, 130));
    auto *shadow = new QGraphicsDropShadowEffect();
    shadow->setOffset(1, 1);
    shadow->setBlurRadius(4);
    shadow->setColor(QColor(0, 0, 0, 230));
    levelLabel->setGraphicsEffect(shadow);
    const QRectF lr = levelLabel->boundingRect();
    levelLabel->setPos(-lr.width() - 14, (barPixmap.height() - lr.height()) / 2.0);
    levelLabel->setZValue(4);
    addToGroup(levelLabel);

    setVisible(false);
    setZValue(100);
}

void FlagMeter::updateProgress(int currentMoment)
{
    if (totalDuration <= 0) return;

    double ratio = qBound(0.0, (double)currentMoment / totalDuration, 1.0);
    double currentX = barWidth * (1.0 - ratio);

    if (zombieHead) {
        zombieHead->setPos(currentX - zombieHead->pixmap().width() / 2.0, zombieHead->pos().y());
    }
    if (progressFullBar && !fullBarPixmap.isNull()) {
        int fillW = qRound(fullBarPixmap.width() * ratio);
        if (fillW > 0) {
            progressFullBar->setPixmap(fullBarPixmap.copy(fullBarPixmap.width() - fillW, 0, fillW, fullBarPixmap.height()));
            progressFullBar->setPos(barWidth - fillW, 0);
        } else {
            progressFullBar->setPixmap(QPixmap());
        }
    }
}

void FlagMeter::showMeter()
{
    setVisible(true);
}
