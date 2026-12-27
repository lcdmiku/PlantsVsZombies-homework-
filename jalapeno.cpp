#include "jalapeno.h"
#include "gamescene.h"
#include <QGraphicsScene>

Jalapeno::Jalapeno(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/Jalapeno/Jalapeno.gif", 100000)
{
    setUneatable();
    Jalapeno::plantAction();
}

void Jalapeno::plantAction()
{
    QTimer::singleShot(FUSE_DURATION_MS, this, [this]() {
        if (isDead) return;
        isDead = true;

        GameScene *gs = getGameScene();
        const QPointF blastCenter = scenePos();

        if (gs) {
            playSoundEffect("qrc:/res/GameRes/audio/ignite.wav");

            // 整行 755x131 烈焰动画（草坪 9 格中心 x=620）
            auto *flame = new MyObject(nullptr, ":/res/GameRes/images/Plants/Jalapeno/JalapenoAttack.gif", Type::Other);
            flame->setPos(620.0, blastCenter.y() - 14.0);
            flame->setZValue(185);
            gs->addItem(flame);
            QTimer::singleShot(850, flame, [flame]() {
                if (flame->scene()) flame->scene()->removeItem(flame);
                flame->deleteLater();
            });

            // 烧毁整条线上的所有存活僵尸（触发焦炭死亡动画）
            for (Zombie *z : gs->getZombies()) {
                if (!z || z->IsDead()) continue;
                if (qAbs(z->y() - blastCenter.y()) <= 55.0) {
                    z->beHeated(FLAME_DAMAGE, DieType::CherryBOMB);
                }
            }
        }

        emit Plant::dead();
        deleteLater();
    });
}

Jalapeno::~Jalapeno()
{
}
