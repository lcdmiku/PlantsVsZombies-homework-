#include "gloomshroom.h"
#include "gamescene.h"
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPointer>
#include <QVector>

namespace {
// GloomShroomBullet.gif 是 210x2400 的 12 帧竖向精灵图（每帧 210x200），一次性切片缓存
const QVector<QPixmap>& gloomRingFrames()
{
    static QVector<QPixmap> frames;
    if (!frames.isEmpty()) return frames;

    QPixmap sheet(":/res/GameRes/images/Plants/GloomShroom/GloomShroomBullet.gif");
    if (sheet.isNull()) return frames;

    constexpr int kFrameCount = 12;
    const int fh = sheet.height() / kFrameCount;
    const int fw = sheet.width();
    frames.reserve(kFrameCount);
    for (int i = 0; i < kFrameCount; ++i) {
        frames.push_back(sheet.copy(0, i * fh, fw, fh));
    }
    return frames;
}
} // namespace

GloomShroom::GloomShroom(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/GloomShroom/GloomShroom.gif", 120)
{
    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead) return;
        GameScene *gs = getGameScene();
        if (!gs) return;

        const QPointF p = scenePos();
        bool hasTarget = false;
        for (Zombie *z : gs->getZombies()) {
            if (!z || z->IsDead()) continue;
            if (qAbs(z->x() - p.x()) <= RANGE_X && qAbs(z->y() - p.y()) <= RANGE_Y) {
                hasTarget = true;
                break;
            }
        }
        if (hasTarget) {
            emit findZombie(nullptr);
        }
    });
    m_detectTimer->start(1800 / bulletSpeedRate);
    GloomShroom::plantAction();
}

void GloomShroom::damageRing()
{
    if (isDead) return;
    GameScene *gs = getGameScene();
    if (!gs) return;
    const QPointF p = scenePos();
    const int dmg = static_cast<int>(PULSE_DAMAGE * bulletPowerRate);
    for (Zombie *z : gs->getZombies()) {
        if (!z || z->IsDead()) continue;
        if (qAbs(z->x() - p.x()) <= RANGE_X && qAbs(z->y() - p.y()) <= RANGE_Y) {
            z->beHeated(dmg, DieType::Normal);
        }
    }
}

void GloomShroom::plantAction()
{
    connect(this, &Plant::findZombie, this, [this](MyObject *zombie) {
        Q_UNUSED(zombie);
        if (isDead || !scene()) return;

        CurrentGif = ":/res/GameRes/images/Plants/GloomShroom/GloomShroomAttack.gif";
        ToCurrentGif();
        playSoundEffect("qrc:/res/GameRes/audio/splat3.wav");

        // 播放 12 帧八方向紫雾环特效（挂载在 GameScene 上，使用 shared_ptr 防重清理杜绝双删）
        const QVector<QPixmap> &ringFrames = gloomRingFrames();
        if (!ringFrames.isEmpty() && getGameScene()) {
            GameScene *gs = getGameScene();
            QPointer<GameScene> weakScene(gs);
            auto *fx = new QGraphicsPixmapItem(ringFrames[0]);
            const QPointF center = scenePos();
            fx->setPos(center.x() - ringFrames[0].width() / 2.0,
                       center.y() - ringFrames[0].height() / 2.0);
            fx->setZValue(60);
            gs->addItem(fx);

            QTimer *fxTimer = new QTimer(gs);
            auto idx = std::make_shared<int>(0);
            connect(fxTimer, &QTimer::timeout, gs, [weakScene, fx, fxTimer, idx, &ringFrames]() {
                (*idx)++;
                if (!weakScene || *idx >= ringFrames.size()) {
                    fxTimer->stop();
                    if (weakScene && fx->scene() == weakScene.data()) {
                        weakScene->removeItem(fx);
                        delete fx;
                    }
                    fxTimer->deleteLater();
                    return;
                }
                fx->setPixmap(ringFrames[*idx]);
            });
            fxTimer->start(55);
        }

        // 原版机制：单轮连续喷出 4 次穿透毒雾
        damageRing();
        QTimer::singleShot(150, this, [this]() { damageRing(); });
        QTimer::singleShot(300, this, [this]() { damageRing(); });
        QTimer::singleShot(450, this, [this]() { damageRing(); });

        QTimer::singleShot(680, this, [this]() {
            if (isDead) return;
            CurrentGif = ":/res/GameRes/images/Plants/GloomShroom/GloomShroom.gif";
            ToCurrentGif();
        });
    });
}

GloomShroom::~GloomShroom()
{
}
