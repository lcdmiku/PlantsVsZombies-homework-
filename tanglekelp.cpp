#include "tanglekelp.h"
#include "gamescene.h"
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPointer>
#include <QVector>

namespace {
// splash.png 为 776x88 的 8 帧横向水花精灵图（每帧 97x88）
const QVector<QPixmap>& kelpSplashFrames()
{
    static QVector<QPixmap> frames;
    if (!frames.isEmpty()) return frames;

    QPixmap sheet(":/res/GameRes/images/Plants/TangleKlep/splash.png");
    if (sheet.isNull()) return frames;

    constexpr int kCount = 8;
    const int fw = sheet.width() / kCount;
    const int fh = sheet.height();
    frames.reserve(kCount);
    for (int i = 0; i < kCount; ++i) {
        frames.push_back(sheet.copy(i * fw, 0, fw, fh));
    }
    return frames;
}
} // namespace

TangleKelp::TangleKelp(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/TangleKlep/Float.gif", 100)
{
    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead || grabbing) return;
        GameScene *gs = getGameScene();
        if (!gs) return;

        const QPointF p = scenePos();
        Zombie *target = nullptr;
        qreal bestDist = 1e9;
        for (Zombie *z : gs->getZombies()) {
            if (!z || z->IsDead()) continue;
            const qreal dx = z->x() - p.x();
            if (dx >= GRAB_BACK_X && dx <= GRAB_FRONT_X && qAbs(z->y() - p.y()) <= 50.0) {
                const qreal d = qAbs(dx);
                if (d < bestDist) {
                    bestDist = d;
                    target = z;
                }
            }
        }
        if (!target) return;

        grabbing = true;
        setUneatable();
        m_detectTimer->stop();
        playSoundEffect("qrc:/res/GameRes/audio/chomp.wav");

        // 在目标僵尸处显示缠绕藤蔓 Grab.png + 8 帧水花溅射（全部通过 QPointer 安全托管）
        QPointer<TangleKelp> weakSelf(this);
        QPointer<GameScene> weakScene(gs);
        QPointer<Zombie> weakTarget(target);
        const QPointF grabPos = target->pos();

        QGraphicsPixmapItem *grabFx = nullptr;
        if (QPixmap grabPix(":/res/GameRes/images/Plants/TangleKlep/Grab.png"); !grabPix.isNull() && scene()) {
            grabFx = new QGraphicsPixmapItem(grabPix);
            grabFx->setPos(grabPos.x() - grabPix.width() / 2.0, grabPos.y() - grabPix.height() / 2.0 + 18.0);
            grabFx->setZValue(90);
            scene()->addItem(grabFx);
        }

        const QVector<QPixmap> &splashes = kelpSplashFrames();
        if (!splashes.isEmpty() && scene()) {
            auto *splashFx = new QGraphicsPixmapItem(splashes[0]);
            splashFx->setPos(grabPos.x() - splashes[0].width() / 2.0, grabPos.y() - splashes[0].height() / 2.0 + 12.0);
            splashFx->setZValue(95);
            scene()->addItem(splashFx);

            QTimer *spTimer = new QTimer(gs);
            auto idx = std::make_shared<int>(0);
            connect(spTimer, &QTimer::timeout, gs, [weakScene, splashFx, spTimer, idx, &splashes]() {
                (*idx)++;
                if (!weakScene || *idx >= splashes.size()) {
                    spTimer->stop();
                    if (weakScene && splashFx->scene() == weakScene.data()) {
                        weakScene->removeItem(splashFx);
                        delete splashFx;
                    }
                    spTimer->deleteLater();
                    return;
                }
                splashFx->setPixmap(splashes[*idx]);
            });
            spTimer->start(55);
        }

        QTimer::singleShot(380, gs, [weakSelf, weakScene, weakTarget, grabFx]() {
            if (grabFx && weakScene && grabFx->scene() == weakScene.data()) {
                weakScene->removeItem(grabFx);
                delete grabFx;
            }
            if (weakTarget && !weakTarget->IsDead()) {
                weakTarget->beHeated(99999, DieType::Normal);
            }
            if (weakSelf && !weakSelf->IsDead()) {
                weakSelf->DealDead();
            }
        });
    });

    m_detectTimer->start(120);
    TangleKelp::plantAction();
}

void TangleKelp::plantAction()
{
}

TangleKelp::~TangleKelp()
{
}
