#include "peashooter.h"
#include "bullet.h"
#include "animate.h"
#include "gamescene.h"
#include <QGraphicsScene>

Peashooter::Peashooter(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Peashooter.gif", 100), bulletHz(34)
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
    Peashooter::plantAction();
}

void Peashooter::plantAction()
{
    connect(this, &Plant::findZombie, this, [=](MyObject *zombie) {
        Q_UNUSED(zombie);
        if (scene() && Bullet::bulletNum < Bullet::delNum + 200) {
            Bullet *bullet = new Bullet(":/res/GameRes/images/Plants/PB00.gif", 20 * bulletPowerRate);
            connect(this, &MyObject::GameOver, bullet, &MyObject::GameOver);
            bullet->setPos(this->scenePos() + QPointF(40, -20));
            bullet->setBombGif(":/res/GameRes/images/Plants/PeaBulletHit.gif");
            Animate(bullet).speed(AnimationType::Move, bullet->getSpeed() * bulletSpeedRate).move(QPointF(900, 0));
            scene()->addItem(bullet);
        }
    });
}

Peashooter::~Peashooter()
{
    delete m_detectTimer;
}
