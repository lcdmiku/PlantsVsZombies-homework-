#include "repeater.h"
#include "bullet.h"
#include "gamescene.h"
#include <QGraphicsScene>

Repeater::Repeater(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Repeater.gif", 100), bulletHz(34)
{
    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [=]() {
        GameScene *gs = getGameScene();
        if (!gs) return;
        const QPointF p = scenePos();
        if (gs->hasZombieInRange(p.x(), p.y())) {
            emit findZombie(nullptr);
        }
    });
    m_detectTimer->start(1500 / bulletSpeedRate);
    Repeater::plantAction();
}

void Repeater::fireOnePea()
{
    if (isDead || !scene() || Bullet::bulletNum >= Bullet::delNum + 200) return;
    Bullet *bullet = new Bullet(":/res/GameRes/images/Plants/PB00.gif", 20 * bulletPowerRate);
    connect(this, &MyObject::GameOver, bullet, &MyObject::GameOver);
    bullet->setPos(this->scenePos() + QPointF(40, -20));
    bullet->setBombGif(":/res/GameRes/images/Plants/PeaBulletHit.gif");
    bullet->setSpeed(bullet->getSpeed() * bulletSpeedRate);
    scene()->addItem(bullet);
}

void Repeater::plantAction()
{
    connect(this, &Plant::findZombie, this, [=](MyObject *zombie) {
        Q_UNUSED(zombie);
        fireOnePea();
        // 220ms 后连射第二颗豌豆（原版经典双发节奏）
        QTimer::singleShot(220, this, [this]() {
            fireOnePea();
        });
    });
}

Repeater::~Repeater()
{
}
