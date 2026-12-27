#include "squash.h"
#include "gamescene.h"
#include <QPointer>
#include <QPropertyAnimation>

Squash::Squash(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/Squash/Squash.gif", 100)
{
    actionTimer = new QTimer(this);
    actionTimer->setSingleShot(true);

    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead || state != State::Idle) return;
        GameScene *gs = getGameScene();
        if (!gs) return;

        const QPointF p = scenePos();
        Zombie *target = nullptr;
        qreal bestDist = 1e9;
        for (Zombie *z : gs->getZombies()) {
            if (!z || z->IsDead()) continue;
            const qreal dx = z->x() - p.x();
            if (dx >= DETECT_BACK_X && dx <= DETECT_FRONT_X && qAbs(z->y() - p.y()) <= 55.0) {
                const qreal dist = qAbs(dx);
                if (dist < bestDist) {
                    bestDist = dist;
                    target = z;
                }
            }
        }
        if (!target) return;

        // 锁定目标：进入不可啃咬状态，歪头瞪向目标方向
        state = State::Aiming;
        setUneatable();
        setZValue(30);
        m_detectTimer->stop();

        targetSceneX = target->x();
        targetSceneY = p.y();
        const bool onLeft = (targetSceneX < p.x());
        CurrentGif = onLeft
            ? ":/res/GameRes/images/Plants/Squash/SquashL.PNG"
            : ":/res/GameRes/images/Plants/Squash/SquashR.png";
        ToCurrentGif();

        QPointer<Zombie> weakTarget(target);
        disconnect(actionTimer, &QTimer::timeout, nullptr, nullptr);
        connect(actionTimer, &QTimer::timeout, this, [this, weakTarget]() {
            if (isDead) return;
            state = State::Smashing;
            // 若目标仍存活，实时修正最终砸落点
            if (weakTarget && !weakTarget->IsDead()) {
                targetSceneX = weakTarget->x();
            }

            CurrentGif = ":/res/GameRes/images/Plants/Squash/SquashAttack.gif";
            ToCurrentGif();

            // 水平平滑跳向目标 X（纵向跃起与猛砸已由 SquashAttack.gif 帧动画自带）
            const qreal dx = targetSceneX - scenePos().x();
            auto *moveAnim = new QPropertyAnimation(this, "pos", this);
            moveAnim->setDuration(420);
            moveAnim->setStartValue(pos());
            moveAnim->setEndValue(QPointF(pos().x() + dx, pos().y()));
            moveAnim->setEasingCurve(QEasingCurve::InOutQuad);
            moveAnim->start(QAbstractAnimation::DeleteWhenStopped);

            // 440ms 砸落瞬间：对落点附近同行的所有僵尸造成 1800 点重压伤害
            disconnect(actionTimer, &QTimer::timeout, nullptr, nullptr);
            connect(actionTimer, &QTimer::timeout, this, [this]() {
                if (isDead) return;
                playSoundEffect("qrc:/res/GameRes/audio/chomp.wav");
                playSoundEffect("qrc:/res/GameRes/audio/splat3.wav");

                if (GameScene *gs = getGameScene()) {
                    const qreal hitX = scenePos().x();
                    const qreal hitY = targetSceneY;
                    for (Zombie *z : gs->getZombies()) {
                        if (!z || z->IsDead()) continue;
                        if (qAbs(z->x() - hitX) <= SMASH_RADIUS_X &&
                            qAbs(z->y() - hitY) <= 55.0) {
                            z->beHeated(SMASH_DAMAGE, DieType::Normal);
                        }
                    }
                }

                // 压扁停留 380ms 后消失并释放草坪格
                disconnect(actionTimer, &QTimer::timeout, nullptr, nullptr);
                connect(actionTimer, &QTimer::timeout, this, [this]() {
                    if (isDead) return;
                    DealDead();
                });
                actionTimer->start(380);
            });
            actionTimer->start(440);
        });
        actionTimer->start(360);
    });

    m_detectTimer->start(120);
    Squash::plantAction();
}

QRectF Squash::boundingRect() const
{
    return QRectF(-50.0, -113.0 + DRAW_OFFSET_Y, 100.0, 226.0);
}

void Squash::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->save();
    painter->translate(0.0, DRAW_OFFSET_Y);
    Plant::paint(painter, option, widget);
    painter->restore();
}

void Squash::plantAction()
{
    // 侦测与砸击由 m_detectTimer 与 actionTimer 驱动
}

void Squash::GamePause()
{
    Plant::GamePause();
    if (actionTimer && actionTimer->isActive()) {
        actionRemainingMs = qMax(50, actionTimer->remainingTime());
        actionTimer->stop();
    }
}

void Squash::GameContinue()
{
    Plant::GameContinue();
    if (actionTimer && actionRemainingMs > 0 && !isDead) {
        actionTimer->start(actionRemainingMs);
        actionRemainingMs = 0;
    }
}

Squash::~Squash()
{
}
