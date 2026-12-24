#ifndef SUNSHROOM_H
#define SUNSHROOM_H

#include "plant.h"
#include "sunlight.h"

// 阳光菇：25 阳光，初期每 15s 产 15 点小阳光，45s 后长大为成熟阳光菇，改产 25 点标准阳光
class SunShroom : public Plant
{
    Q_OBJECT
    QTimer *growTimer = nullptr;
    int growRemainingMs = 0;
    bool grown = false;

    static constexpr int SUN_INTERVAL_MS = 15000;
    static constexpr int GROW_DURATION_MS = 45000;

public:
    explicit SunShroom(QGraphicsObject *parent = nullptr);
    ~SunShroom() override;

    // 允许事件（如 Scary 大人催熟）立刻长大
    void growNow();
    bool isGrown() const { return grown; }

signals:
    void sunlightProduce(SunLight *sunlight);

protected:
    void plantAction() override;

public slots:
    void GamePause() override;
    void GameContinue() override;
};

#endif // SUNSHROOM_H
