#include "puffshroom.h"
#include "bullet.h"
#include "gamescene.h"
#include <QGraphicsScene>

PuffShroom::PuffShroom(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/PuffShroom/PuffShroom.gif", 80)
{
    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [=]() {
        GameScene *gs = getGameScene();
        if (!gs) return;
        const QPointF p = scenePos();
        if (gs->hasZombieInRange(p.x(), p.y(), SHORT_RANGE_X)) {
            emit findZombie(nullptr);
        }
    });
    m_detectTimer->start(1500 / bulletSpeedRate);
    PuffShroom::plantAction();
}

void PuffShroom::plantAction()
{
    connect(this, &Plant::findZombie, this, [=](MyObject *zombie) {
        Q_UNUSED(zombie);
        if (isDead || !scene() || Bullet::bulletNum >= Bullet::delNum + 200) return;
        Bullet *bullet = new Bullet(":/res/GameRes/images/Plants/ShroomBullet.gif", 20 * bulletPowerRate);
        connect(this, &MyObject::GameOver, bullet, &MyObject::GameOver);
        bullet->setPos(this->scenePos() + QPointF(24, 6));
        bullet->setBombGif(":/res/GameRes/images/Plants/ShroomBulletHit.gif");
        bullet->setSpeed(bullet->getSpeed() * bulletSpeedRate);
        scene()->addItem(bullet);
        // 短射程孢子最多飞行约 3.2 格后自然消散
        QTimer::singleShot(1100, bullet, [bullet]() {
            if (!bullet->IsDead()) {
                if (bullet->scene()) bullet->scene()->removeItem(bullet);
                bullet->deleteLater();
            }
        });
    });
}

PuffShroom::~PuffShroom()
{
}
