#include "snowpeashooter.h"
#include "snowpea.h"
#include "animate.h"
#include "gamescene.h"
#include <QGraphicsScene>

SnowPeashooter::SnowPeashooter(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/SnowPea.gif", 100), bulletHz(34)
{
    m_detectTimer = new QTimer();
    connect(m_detectTimer, &QTimer::timeout, this, [=]() {
        GameScene *gs = getGameScene();
        if (!gs) return;
        const QPointF p = scenePos();
        if (gs->hasZombieInRange(p.x(), p.y())) {
            emit findZombie(nullptr);
        }
    });
    m_detectTimer->start(1500 / bulletSpeedRate);
    SnowPeashooter::plantAction();
}

void SnowPeashooter::plantAction()
{
    connect(this, &Plant::findZombie, this, [=](MyObject *zombie) {
        Q_UNUSED(zombie);
        if (scene() && Bullet::bulletNum < Bullet::delNum + 200) {
            SnowPea *bullet = new SnowPea(":/res/GameRes/images/Plants/PB-10.gif", 15 * bulletPowerRate);
            connect(this, &MyObject::GameOver, bullet, &MyObject::GameOver);
            bullet->setPos(this->scenePos() + QPointF(40, -20));
            Animate(bullet).speed(AnimationType::Move, bullet->getSpeed() * bulletSpeedRate)
                .move(QPointF(900, 0));
            scene()->addItem(bullet);
        }
    });
}

SnowPeashooter::~SnowPeashooter()
{
    delete m_detectTimer;
}
