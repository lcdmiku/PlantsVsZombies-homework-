#include "splitpea.h"
#include "bullet.h"
#include "gamescene.h"
#include <QGraphicsScene>

SplitPea::SplitPea(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/SplitPea/SplitPea.gif", 100)
{
    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead) return;
        GameScene *gs = getGameScene();
        if (!gs) return;

        const QPointF p = scenePos();
        bool hasFront = false;
        bool hasBack = false;
        for (Zombie *z : gs->getZombies()) {
            if (!z || z->IsDead()) continue;
            if (qAbs(z->y() - p.y()) > 55.0) continue;
            const qreal dx = z->x() - p.x();
            if (dx >= -15.0 && dx <= 720.0) hasFront = true;
            if (dx <= 15.0 && dx >= -720.0) hasBack = true;
            if (hasFront && hasBack) break;
        }

        if (hasFront) fireForward();
        if (hasBack) fireBackward();
    });
    m_detectTimer->start(1500 / bulletSpeedRate);
    SplitPea::plantAction();
}

void SplitPea::fireForward()
{
    if (isDead || !scene() || Bullet::bulletNum >= Bullet::delNum + 200) return;
    Bullet *bullet = new Bullet(":/res/GameRes/images/Plants/PB00.gif", 20 * bulletPowerRate);
    connect(this, &MyObject::GameOver, bullet, &MyObject::GameOver);
    bullet->setPos(scenePos() + QPointF(40.0, -18.0));
    bullet->setBombGif(":/res/GameRes/images/Plants/PeaBulletHit.gif");
    bullet->setSpeed(bullet->getSpeed() * bulletSpeedRate);
    scene()->addItem(bullet);
}

void SplitPea::fireBackward()
{
    auto spawnBackPea = [this]() {
        if (isDead || !scene() || Bullet::bulletNum >= Bullet::delNum + 200) return;
        Bullet *bullet = new Bullet(":/res/GameRes/images/Plants/PB00.gif", 20 * bulletPowerRate);
        connect(this, &MyObject::GameOver, bullet, &MyObject::GameOver);
        bullet->setPos(scenePos() + QPointF(-40.0, -18.0));
        bullet->setBombGif(":/res/GameRes/images/Plants/PeaBulletHit.gif");
        bullet->setVelocity(-bullet->getSpeed() * bulletSpeedRate, 0.0);
        scene()->addItem(bullet);
    };

    // 原版机制：向后连发两颗豌豆
    spawnBackPea();
    QTimer::singleShot(160, this, spawnBackPea);
}

void SplitPea::plantAction()
{
    // 前后独立索敌与射击由 m_detectTimer 驱动
}

SplitPea::~SplitPea()
{
}
