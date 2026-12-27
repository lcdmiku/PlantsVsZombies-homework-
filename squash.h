#ifndef SQUASH_H
#define SQUASH_H

#include "plant.h"

// 窝瓜：发现前后临近僵尸时歪头锁定，随后高高跃起并重重砸扁目标格内的所有僵尸
class Squash : public Plant
{
    Q_OBJECT
    enum class State { Idle, Aiming, Smashing };
    State state = State::Idle;
    QTimer *actionTimer = nullptr;
    int actionRemainingMs = 0;
    qreal targetSceneX = 0.0;
    qreal targetSceneY = 0.0;

    static constexpr qreal DRAW_OFFSET_Y = -70.0;   // 100x226 素材主体在底部，上移对齐草坪格
    static constexpr qreal DETECT_BACK_X = -45.0;   // 身后紧贴也可触发
    static constexpr qreal DETECT_FRONT_X = 135.0;  // 前方约 1.5 格
    static constexpr qreal SMASH_RADIUS_X = 70.0;   // 砸落范围（可同时压扁重叠僵尸）
    static constexpr int SMASH_DAMAGE = 1800;       // 原版秒杀级重击伤害

public:
    explicit Squash(QGraphicsObject *parent = nullptr);
    ~Squash() override;

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    void plantAction() override;

public slots:
    void GamePause() override;
    void GameContinue() override;
};

#endif // SQUASH_H
