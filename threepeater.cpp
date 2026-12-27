#include "threepeater.h"
#include "bullet.h"
#include "gamescene.h"
#include "plantarea.h"
#include <QGraphicsScene>

Threepeater::Threepeater(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/Threepeater/Threepeater.gif", 100)
{
    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead) return;
        GameScene *gs = getGameScene();
        if (!gs) return;

        const QPointF p = scenePos();
        auto *area = dynamic_cast<PlantArea*>(parentItem());
        const int myRow = area ? area->r() : -1;
        const int maxRow = gs->rowCount() - 1;
        const qreal rh = gs->rowHeight();

        bool triggered = gs->hasZombieInRange(p.x(), p.y());
        if (!triggered && (myRow < 0 || myRow > 0)) {
            triggered = gs->hasZombieInRange(p.x(), p.y() - rh);
        }
        if (!triggered && (myRow < 0 || myRow < maxRow)) {
            triggered = gs->hasZombieInRange(p.x(), p.y() + rh);
        }
        if (triggered) {
            emit findZombie(nullptr);
        }
    });
    m_detectTimer->start(1500 / bulletSpeedRate);
    Threepeater::plantAction();
}

void Threepeater::plantAction()
{
    connect(this, &Plant::findZombie, this, [this](MyObject *zombie) {
        Q_UNUSED(zombie);
        if (isDead || !scene() || Bullet::bulletNum >= Bullet::delNum + 200) return;

        auto *area = dynamic_cast<PlantArea*>(parentItem());
        const int myRow = area ? area->r() : 2;
        GameScene *gs = getGameScene();
        const int maxRow = gs ? (gs->rowCount() - 1) : 4;
        const qreal rh = gs ? gs->rowHeight() : 94.0;
        const QPointF origin = scenePos() + QPointF(38.0, -18.0);

        auto spawnPea = [this, origin, rh](int rowOffset) {
            Bullet *bullet = new Bullet(":/res/GameRes/images/Plants/PB00.gif", 20 * bulletPowerRate);
            connect(this, &MyObject::GameOver, bullet, &MyObject::GameOver);
            bullet->setPos(origin);
            bullet->setBombGif(":/res/GameRes/images/Plants/PeaBulletHit.gif");
            bullet->setSpeed(bullet->getSpeed() * bulletSpeedRate);
            if (rowOffset != 0) {
                bullet->setTargetY(origin.y() + rowOffset * rh, 320.0);
            }
            scene()->addItem(bullet);
        };

        // 中路必射；顶行不向上射，底行不向下射
        spawnPea(0);
        if (myRow > 0) spawnPea(-1);
        if (myRow < maxRow) spawnPea(+1);
    });
}

Threepeater::~Threepeater()
{
}
