#include "bullet.h"
#include "animate.h"
#include "gamescene.h"

int Bullet::bulletNum = 0;
int Bullet::delNum = 0;

Bullet::Bullet(QString objPath, int power)
    : MyObject(nullptr, objPath, Type::Bullet), power(power), speed(200), bomb(),
      bombSound("qrc:/res/GameRes/audio/splat3.wav")
{
    bulletNum++;
    Hz = 30;

    // 不连接 MyObject::Meet（避免每颗子弹做全场景 collidingItems O(N^2) 碰撞），
    // 改用 GameScene::findHitZombie 仅扫描存活僵尸列表，性能提升一个数量级
    timer->setInterval(50);
    connect(this->timer, &QTimer::timeout, this, [=]() {
        if (isDead) return;
        GameScene *gamescene = getGameScene();
        if (!gamescene) return;

        if (Zombie *zombie = gamescene->findHitZombie(scenePos())) {
            DealZombie(zombie);
            dealBomb();
            return;
        }

        // 超出场景边界时删除
        const qreal sceneWidth = gamescene->width();
        const qreal sceneHeight = gamescene->height();
        const qreal buffer = 100;
        if (x() < -buffer || x() > sceneWidth + buffer || y() < -buffer || y() > sceneHeight + buffer) {
            dealBomb();
        }
    });
}

void Bullet::DealZombie(Zombie *zombie)
{
    if (zombie && zombie->getObjType() == Type::ZOMBIE && !zombie->IsDead()) {
        zombie->beHeated(power, DieType::Normal);
    }
}

void Bullet::dealBomb()
{
    if (!isDead) {
        isDead = true;
        Animate(this).stop(AnimationType::Move);
        setCurrentGif();
        ToCurrentGif();
        playSoundEffect(bombSound);
        QTimer::singleShot(100, this, [=]() {
            if (scene()) {
                scene()->removeItem(this);
            }
            deleteLater();
        });
    }
}

Bullet::~Bullet()
{
    delNum++;
}
