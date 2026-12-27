#include "chomper.h"
#include "gamescene.h"
#include "zomboni.h"
#include <QPointer>

Chomper::Chomper(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/Chomper/Chomper.gif", 100)
{
    digestTimer = new QTimer(this);
    digestTimer->setSingleShot(true);
    connect(digestTimer, &QTimer::timeout, this, [this]() {
        if (isDead) return;
        state = State::Idle;
        CurrentGif = ":/res/GameRes/images/Plants/Chomper/Chomper.gif";
        ToCurrentGif();
        if (m_detectTimer && !m_detectTimer->isActive()) {
            m_detectTimer->start(250);
        }
    });

    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead || state != State::Idle) return;
        GameScene *gs = getGameScene();
        if (!gs) return;

        const QPointF p = scenePos();
        // 寻找前方 1.5 格内最近的存活僵尸
        Zombie *target = nullptr;
        qreal bestDx = 1e9;
        for (Zombie *z : gs->getZombies()) {
            if (!z || z->IsDead()) continue;
            const qreal dx = z->x() - p.x();
            if (dx >= -15.0 && dx <= BITE_RANGE_X && qAbs(z->y() - p.y()) <= 55.0 && dx < bestDx) {
                bestDx = dx;
                target = z;
            }
        }
        if (!target) return;

        state = State::Attacking;
        m_detectTimer->stop();
        CurrentGif = ":/res/GameRes/images/Plants/Chomper/ChomperAttack.gif";
        ToCurrentGif();
        playSoundEffect("qrc:/res/GameRes/audio/chomp.wav");

        QPointer<Zombie> weakTarget(target);
        QTimer::singleShot(450, this, [this, weakTarget]() {
            if (isDead) return;
            if (weakTarget && !weakTarget->IsDead()) {
                // 对冰车 Boss 仅造成咬击伤害，普通/路障/铁桶/铁门/橄榄球一律一口吞掉
                if (dynamic_cast<Zomboni*>(weakTarget.data())) {
                    weakTarget->beHeated(250, DieType::Normal);
                } else {
                    weakTarget->beHeated(99999, DieType::Normal);
                }
            }
        });

        QTimer::singleShot(900, this, [this]() {
            if (isDead) return;
            state = State::Digesting;
            CurrentGif = ":/res/GameRes/images/Plants/Chomper/ChomperDigest.gif";
            ToCurrentGif();
            digestRemainingMs = 0;
            digestTimer->start(DIGEST_DURATION_MS);
        });
    });

    m_detectTimer->start(250);
    Chomper::plantAction();
}

void Chomper::plantAction()
{
    // 攻击与消化逻辑由 m_detectTimer 与 digestTimer 驱动
}

QRectF Chomper::boundingRect() const
{
    return QRectF(-65.0 + DRAW_OFFSET_X, -57.0 + DRAW_OFFSET_Y, 130.0, 114.0);
}

void Chomper::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->save();
    painter->translate(DRAW_OFFSET_X, DRAW_OFFSET_Y);
    Plant::paint(painter, option, widget);
    painter->restore();
}

void Chomper::GamePause()
{
    Plant::GamePause();
    if (digestTimer && digestTimer->isActive()) {
        digestRemainingMs = qMax(100, digestTimer->remainingTime());
        digestTimer->stop();
    }
}

void Chomper::GameContinue()
{
    Plant::GameContinue();
    if (digestTimer && state == State::Digesting && digestRemainingMs > 0 && !isDead) {
        digestTimer->start(digestRemainingMs);
        digestRemainingMs = 0;
    }
}

Chomper::~Chomper()
{
}
