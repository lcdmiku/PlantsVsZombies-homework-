#include "bullet.h"
#include "gamescene.h"

int Bullet::bulletNum = 0;
int Bullet::delNum = 0;

Bullet::Bullet(QString objPath, int power)
    : MyObject(nullptr, objPath, Type::Bullet), power(power), speed(260), bomb(),
      bombSound("qrc:/res/GameRes/audio/splat3.wav")
{
    bulletNum++;
    Hz = 30;

    // 直接在 33ms 定时器内推进位置 + 命中检测（不再为每颗子弹创建 3 个 QPropertyAnimation 和全局哈希表），
    // 且飞出可视区域右侧 (x > 1080) 立即销毁，彻底消除滞留屏幕外的“幽灵子弹”导致的越玩越卡
    timer->setInterval(33);
    connect(this->timer, &QTimer::timeout, this, [=]() {
        if (isDead) return;
        setX(x() + speed * 0.033);

        GameScene *gamescene = getGameScene();
        if (!gamescene) return;

        if (Zombie *zombie = gamescene->findHitZombie(scenePos())) {
            DealZombie(zombie);
            dealBomb();
            return;
        }

        // 飞出可见视口 (150..1050) 立即静默清理，避免原代码 sceneWidth(1400)+100 永远达不到的泄漏
        if (x() > 1080.0 || x() < 0.0 || y() < -100.0 || y() > 700.0) {
            isDead = true;
            timer->stop();
            if (scene()) scene()->removeItem(this);
            deleteLater();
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
        timer->stop();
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
