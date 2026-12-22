#include "scaredyshroom.h"
#include "bullet.h"
#include "animate.h"
#include "gamescene.h"
#include <QGraphicsScene>

ScaredyShroom::ScaredyShroom(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/ScaredyShroom/ScaredyShroomSleep.gif", 80), bulletHz(34)
{
    m_detectTimer = new QTimer();
    connect(m_detectTimer, &QTimer::timeout, this, [=]() {
        GameScene *gs = getGameScene();
        if (!gs) return;
        const QPointF p = scenePos();
        int flag = gs->checkScaredyRow(p.x(), p.y());
        switch (flag) {
        case 0:
            CurrentGif = ":/res/GameRes/images/Plants/ScaredyShroom/ScaredyShroomSleep.gif";
            break;
        case 1:
            emit findZombie(nullptr);
            CurrentGif = ":/res/GameRes/images/Plants/ScaredyShroom/ScaredyShroom.gif";
            break;
        case 2:
            CurrentGif = ":/res/GameRes/images/Plants/ScaredyShroom/ScaredyShroomCry.gif";
            break;
        default:
            break;
        }
        ToCurrentGif();
    });
    m_detectTimer->start(1400);
    ScaredyShroom::plantAction();
}

void ScaredyShroom::plantAction()
{
    connect(this, &Plant::findZombie, this, [=](MyObject *zombie) {
        Q_UNUSED(zombie);
        if (scene() && Bullet::bulletNum < Bullet::delNum + 200) {
            Bullet *bullet = new Bullet(":/res/GameRes/images/Plants/ShroomBullet.gif", 35 * bulletPowerRate);
            connect(this, &MyObject::GameOver, bullet, &MyObject::GameOver);
            bullet->setPos(this->scenePos() + QPointF(50, 5));
            bullet->setBombGif(":/res/GameRes/images/Plants/ShroomBulletHit.gif");
            Animate(bullet).speed(AnimationType::Move, bullet->getSpeed() * bulletSpeedRate).move(QPointF(900, 0));
            scene()->addItem(bullet);
        }
    });
}

ScaredyShroom::~ScaredyShroom()
{
    delete m_detectTimer;
}
