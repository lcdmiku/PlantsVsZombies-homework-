#include "fumeshroom.h"
#include "gamescene.h"
#include "screenzombie.h"
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>

namespace {
// FumeShroomBullet.gif 是一张 343x496 的竖排 8 帧精灵表（每帧 343x62）
const QVector<QPixmap>& fumeBulletFrames()
{
    static QVector<QPixmap> frames;
    if (frames.isEmpty()) {
        QPixmap sheet(":/res/GameRes/images/Plants/FumeShroom/FumeShroomBullet.gif");
        if (!sheet.isNull()) {
            constexpr int kFrames = 8;
            const int fw = sheet.width();
            const int fh = sheet.height() / kFrames;
            for (int i = 0; i < kFrames; ++i) {
                frames.push_back(sheet.copy(0, i * fh, fw, fh));
            }
        }
    }
    return frames;
}
}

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
        QTimer::singleShot(520, this, [this]() {
            if (isDead) return;
            CurrentGif = ":/res/GameRes/images/Plants/FumeShroom/FumeShroom.gif";
            ToCurrentGif();
        });

        // 逐帧播放 8 帧切片的紫色穿透毒雾（343x62，贴合大喷菇喷口）
        const auto &frames = fumeBulletFrames();
        if (!frames.isEmpty()) {
            auto *fumeItem = new QGraphicsPixmapItem(frames[0], this);
            fumeItem->setPos(32.0, -34.0);
            fumeItem->setZValue(5);
            QTimer *animTimer = new QTimer(this);
            auto idx = std::make_shared<int>(0);
            connect(animTimer, &QTimer::timeout, this, [fumeItem, animTimer, idx, &frames]() {
                (*idx)++;
                if (*idx >= frames.size()) {
                    animTimer->stop();
                    animTimer->deleteLater();
                    if (fumeItem->scene()) fumeItem->scene()->removeItem(fumeItem);
                    delete fumeItem;
                    return;
                }
                fumeItem->setPixmap(frames[*idx]);
            });
            animTimer->start(65);
        }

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
