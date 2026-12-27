#include "seashroom.h"
#include "bullet.h"
#include "gamescene.h"
#include <QGraphicsScene>

SeaShroom::SeaShroom(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/SeaShroom/SeaShroom.gif", 80)
{
    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead) return;
        GameScene *gs = getGameScene();
        if (!gs) return;
        const QPointF p = scenePos();
        if (gs->hasZombieInRange(p.x(), p.y(), SHORT_RANGE_X)) {
            emit findZombie(nullptr);
        }
    });
    m_detectTimer->start(1500 / bulletSpeedRate);
    SeaShroom::plantAction();
}

void SeaShroom::plantAction()
{
    connect(this, &Plant::findZombie, this, [this](MyObject *zombie) {
        Q_UNUSED(zombie);
        if (isDead || !scene() || Bullet::bulletNum >= Bullet::delNum + 200) return;
        Bullet *bullet = new Bullet(":/res/GameRes/images/Plants/ShroomBullet.gif", 20 * bulletPowerRate);
        connect(this, &MyObject::GameOver, bullet, &MyObject::GameOver);
        bullet->setPos(scenePos() + QPointF(24.0, 2.0));
        bullet->setBombGif(":/res/GameRes/images/Plants/ShroomBulletHit.gif");
        bullet->setSpeed(bullet->getSpeed() * bulletSpeedRate);
        scene()->addItem(bullet);

        QTimer::singleShot(1100, bullet, [bullet]() {
            if (!bullet->IsDead()) {
                if (bullet->scene()) bullet->scene()->removeItem(bullet);
                bullet->deleteLater();
            }
        });
    });
}

SeaShroom::~SeaShroom()
{
}
