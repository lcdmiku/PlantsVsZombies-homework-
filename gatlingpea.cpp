#include "gatlingpea.h"
#include "bullet.h"
#include "gamescene.h"
#include <QGraphicsScene>

GatlingPea::GatlingPea(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/GatlingPea/GatlingPea.gif", 100)
{
    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead) return;
        GameScene *gs = getGameScene();
        if (!gs) return;
        const QPointF p = scenePos();
        if (gs->hasZombieInRange(p.x(), p.y())) {
            emit findZombie(nullptr);
        }
    });
    m_detectTimer->start(1500 / bulletSpeedRate);
    GatlingPea::plantAction();
}

void GatlingPea::firePea()
{
    if (isDead || !scene() || Bullet::bulletNum >= Bullet::delNum + 200) return;
    Bullet *bullet = new Bullet(":/res/GameRes/images/Plants/PB00.gif", 20 * bulletPowerRate);
    connect(this, &MyObject::GameOver, bullet, &MyObject::GameOver);
    bullet->setPos(scenePos() + QPointF(42.0, -18.0));
    bullet->setBombGif(":/res/GameRes/images/Plants/PeaBulletHit.gif");
    bullet->setSpeed(bullet->getSpeed() * bulletSpeedRate);
    scene()->addItem(bullet);
}

void GatlingPea::plantAction()
{
    connect(this, &Plant::findZombie, this, [this](MyObject *zombie) {
        Q_UNUSED(zombie);
        firePea();
        QTimer::singleShot(120, this, [this]() { firePea(); });
        QTimer::singleShot(240, this, [this]() { firePea(); });
        QTimer::singleShot(360, this, [this]() { firePea(); });
    });
}

GatlingPea::~GatlingPea()
{
}
