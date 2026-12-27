#include "bullet.h"
#include "gamescene.h"
#include "plant.h"

int Bullet::bulletNum = 0;
int Bullet::delNum = 0;

Bullet::Bullet(QString objPath, int power)
    : MyObject(nullptr, objPath, Type::Bullet), power(power), speed(260),
      canIgnite(objPath.contains("PB00")), bomb(),
      bombSound("qrc:/res/GameRes/audio/splat3.wav")
{
    bulletNum++;
    Hz = 30;

    // 直接在 33ms 定时器内推进位置 + 命中检测（不再为每颗子弹创建 3 个 QPropertyAnimation 和全局哈希表），
    // 且飞出可视区域右侧 (x > 1080) 立即销毁，彻底消除滞留屏幕外的“幽灵子弹”导致的越玩越卡
    timer->setInterval(33);
    connect(this->timer, &QTimer::timeout, this, [=]() {
        if (isDead) return;
        if (useVelocity) {
            setPos(x() + vx * 0.033, y() + vy * 0.033);
        } else {
            setX(x() + speed * 0.033);
            if (hasTargetY) {
                const qreal dy = targetY - y();
                const qreal step = verticalSpeed * 0.033;
                if (qAbs(dy) <= step) {
                    setY(targetY);
                    hasTargetY = false;
                } else {
                    setY(y() + (dy > 0 ? step : -step));
                }
            }
        }

        GameScene *gamescene = getGameScene();
        if (!gamescene) return;

        // 穿过火炬树桩时触发点燃/融化（同一火炬只触发一次）
        if (Plant *tw = gamescene->findTorchwoodAt(scenePos())) {
            if (tw != lastTorchwood.data()) {
                lastTorchwood = tw;
                onPassTorchwood(tw);
            }
        }

        if (Zombie *zombie = gamescene->findHitZombie(scenePos())) {
            DealZombie(zombie);
            dealBomb();
            return;
        }

        // 飞出可见视口 (x: 140..1080, y: 20..640) 立即静默清理
        if (x() > 1080.0 || x() < 140.0 || y() < 20.0 || y() > 640.0) {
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
        // 火球豌豆命中时对同行临近僵尸造成半额火焰溅射伤害
        if (isFirePea) {
            if (GameScene *gs = getGameScene()) {
                const qreal hitX = zombie->x();
                const qreal hitY = zombie->y();
                const int splashDmg = qMax(1, power / 2);
                for (Zombie *other : gs->getZombies()) {
                    if (!other || other == zombie || other->IsDead()) continue;
                    if (qAbs(other->x() - hitX) <= 52.0 && qAbs(other->y() - hitY) <= 55.0) {
                        other->beHeated(splashDmg, DieType::Normal);
                    }
                }
            }
        }
    }
}

void Bullet::onPassTorchwood(Plant *tw)
{
    Q_UNUSED(tw);
    if (!canIgnite || isFirePea) return;
    isFirePea = true;
    power *= 2;
    CurrentGif = ":/res/GameRes/images/Plants/PB10.gif";
    ToCurrentGif();
    bomb = ":/res/GameRes/images/Plants/Torchwood/SputteringFire.gif";
    bombSound = "qrc:/res/GameRes/audio/firepea.wav";
    playSoundEffect("qrc:/res/GameRes/audio/firepea.wav");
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
