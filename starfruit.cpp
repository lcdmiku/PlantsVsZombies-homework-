#include "starfruit.h"
#include "bullet.h"
#include "gamescene.h"
#include <QGraphicsScene>

Starfruit::Starfruit(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/Starfruit/Starfruit.gif", 100)
{
    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead) return;
        GameScene *gs = getGameScene();
        if (!gs) return;

        const QPointF p = scenePos();
        // 检测 5 条射线走廊（上、下、左、右上 30°、右下 30°）内是否存在存活僵尸
        bool hasTarget = false;
        for (Zombie *z : gs->getZombies()) {
            if (!z || z->IsDead()) continue;
            const qreal dx = z->x() - p.x();
            const qreal dy = z->y() - p.y();
            const bool upOrDown   = (qAbs(dx) <= 60.0);
            const bool leftLane   = (dx <= 15.0 && qAbs(dy) <= 55.0);
            const bool rightUp    = (dx >= -15.0 && qAbs(dy + dx * 0.577) <= 65.0);
            const bool rightDown  = (dx >= -15.0 && qAbs(dy - dx * 0.577) <= 65.0);
            if (upOrDown || leftLane || rightUp || rightDown) {
                hasTarget = true;
                break;
            }
        }
        if (hasTarget) {
            emit findZombie(nullptr);
        }
    });
    m_detectTimer->start(1500 / bulletSpeedRate);
    Starfruit::plantAction();
}

void Starfruit::plantAction()
{
    connect(this, &Plant::findZombie, this, [this](MyObject *zombie) {
        Q_UNUSED(zombie);
        if (isDead || !scene() || Bullet::bulletNum >= Bullet::delNum + 200) return;

        const QPointF origin = scenePos();
        const qreal spd = 270.0 * bulletSpeedRate;
        // 原版五方向：上、下、左、右上(-30°)、右下(+30°)
        const QPointF dirs[5] = {
            {  0.0,   -1.0 },
            {  0.0,    1.0 },
            { -1.0,    0.0 },
            {  0.866, -0.5 },
            {  0.866,  0.5 }
        };

        for (const QPointF &d : dirs) {
            Bullet *star = new Bullet(":/res/GameRes/images/Plants/Starfruit/Star.gif", 20 * bulletPowerRate);
            connect(this, &MyObject::GameOver, star, &MyObject::GameOver);
            star->setPos(origin + QPointF(d.x() * 20.0, d.y() * 20.0));
            star->setVelocity(d.x() * spd, d.y() * spd);
            scene()->addItem(star);
        }
    });
}

Starfruit::~Starfruit()
{
}
