#include "iceshroom.h"
#include "gamescene.h"
#include <QGraphicsRectItem>
#include <QGraphicsScene>

IceShroom::IceShroom(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/IceShroom/IceShroom.gif", 100000)
{
    setUneatable();
    IceShroom::plantAction();
}

void IceShroom::plantAction()
{
    // 种下 800ms 后爆发全屏极寒冻结
    QTimer::singleShot(800, this, [this]() {
        if (isDead) return;
        isDead = true;
        GameScene *gs = getGameScene();
        if (gs) {
            playSoundEffect("qrc:/res/GameRes/audio/frozen.wav");

            // 原版风格全屏冰蓝闪光特效
            auto *flash = new QGraphicsRectItem(gs->sceneRect());
            flash->setBrush(QColor(135, 206, 250, 105));
            flash->setPen(Qt::NoPen);
            flash->setZValue(180);
            gs->addItem(flash);
            QTimer::singleShot(500, gs, [gs, flash]() {
                gs->removeItem(flash);
                delete flash;
            });

            // 冻结场上所有存活僵尸 4 秒 + 随后 10 秒寒冰减速 + 20 点冻伤
            for (Zombie *z : gs->getZombies()) {
                if (z && !z->IsDead()) {
                    z->beHeated(20, DieType::Normal);
                    if (!z->IsDead()) {
                        z->freeze(4000, 10000);
                    }
                }
            }
        }
        emit Plant::dead();
        deleteLater();
    });
}

IceShroom::~IceShroom()
{
}
