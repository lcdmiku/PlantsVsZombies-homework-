#include "fumeshroom.h"
#include "gamescene.h"
#include "screenzombie.h"
#include <QGraphicsScene>

FumeShroom::FumeShroom(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/FumeShroom/FumeShroom.gif", 80)
{
    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead) return;
        GameScene *gs = getGameScene();
        if (!gs) return;
        const QPointF p = scenePos();
        if (gs->hasZombieInRange(p.x(), p.y(), FUME_RANGE_X)) {
            emit findZombie(nullptr);
        }
    });
    m_detectTimer->start(1500 / bulletSpeedRate);
    FumeShroom::plantAction();
}

void FumeShroom::plantAction()
{
    connect(this, &Plant::findZombie, this, [this](MyObject *zombie) {
        Q_UNUSED(zombie);
        if (isDead || !scene()) return;
        GameScene *gs = getGameScene();
        if (!gs) return;

        // 切换喷射动画
        CurrentGif = ":/res/GameRes/images/Plants/FumeShroom/FumeShroomAttack.gif";
        ToCurrentGif();
        QTimer::singleShot(550, this, [this]() {
            if (isDead) return;
            CurrentGif = ":/res/GameRes/images/Plants/FumeShroom/FumeShroom.gif";
            ToCurrentGif();
        });

        // 在大喷菇前方播放紫色穿透毒雾特效（复用共享 GifFrames）
        MyObject *fumeFx = new MyObject(this, ":/res/GameRes/images/Plants/FumeShroom/FumeShroomBullet.gif", Type::Other);
        fumeFx->setPos(175.0, -8.0);
        fumeFx->setZValue(5);
        QTimer::singleShot(600, fumeFx, &QObject::deleteLater);

        playSoundEffect("qrc:/res/GameRes/audio/splat3.wav");

        // 穿透伤害：同行前方 4 格内所有存活僵尸全部吃伤害（对铁栅门僵尸额外穿透加成）
        const QPointF p = scenePos();
        const int baseDmg = qRound(25 * bulletPowerRate);
        for (Zombie *z : gs->getZombies()) {
            if (!z || z->IsDead()) continue;
            const qreal dx = z->x() - p.x();
            if (dx >= -15.0 && dx <= FUME_RANGE_X && qAbs(z->y() - p.y()) <= 55.0) {
                const int dmg = dynamic_cast<ScreenZombie*>(z) ? qRound(35 * bulletPowerRate) : baseDmg;
                z->beHeated(dmg, DieType::Normal);
            }
        }
    });
}

FumeShroom::~FumeShroom()
{
}
