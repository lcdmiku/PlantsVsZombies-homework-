#include "doomshroom.h"
#include "gamescene.h"
#include "plantarea.h"
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QPointer>

DoomShroom::DoomShroom(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/DoomShroom/BeginBoom.gif", 100000)
{
    setUneatable();
    DoomShroom::plantAction();
}

void DoomShroom::plantAction()
{
    // 蓄力 950ms 后核爆清屏并留下弹坑
    QTimer::singleShot(950, this, [this]() {
        if (isDead) return;
        isDead = true;

        GameScene *gs = getGameScene();
        QPointer<PlantArea> hostArea = dynamic_cast<PlantArea*>(parentItem());
        const QPointF blastCenter = scenePos();

        if (gs) {
            playSoundEffect("qrc:/res/GameRes/audio/ignite2.wav");

            // 1) 全屏紫白核爆闪光
            auto *flash = new QGraphicsRectItem(gs->sceneRect());
            flash->setBrush(QColor(220, 150, 255, 130));
            flash->setPen(Qt::NoPen);
            flash->setZValue(185);
            gs->addItem(flash);
            QTimer::singleShot(350, gs, [gs, flash]() {
                gs->removeItem(flash);
                delete flash;
            });

            // 2) 原版巨大蘑菇云 Boom.png
            QPixmap cloudPix(":/res/GameRes/images/Plants/DoomShroom/Boom.png");
            if (!cloudPix.isNull()) {
                auto *cloud = new QGraphicsPixmapItem(cloudPix);
                cloud->setPos(blastCenter.x() - cloudPix.width() / 2.0,
                              blastCenter.y() - cloudPix.height() + 45.0);
                cloud->setZValue(190);
                gs->addItem(cloud);
                QTimer::singleShot(1100, gs, [gs, cloud]() {
                    gs->removeItem(cloud);
                    delete cloud;
                });
            }

            // 3) 摧毁超大范围内（约 5x5 格）的所有存活僵尸
            for (Zombie *z : gs->getZombies()) {
                if (!z || z->IsDead()) continue;
                if (qAbs(z->x() - blastCenter.x()) <= BLAST_RADIUS_X &&
                    qAbs(z->y() - blastCenter.y()) <= BLAST_RADIUS_Y) {
                    z->beHeated(2000, DieType::CherryBOMB);
                }
            }
        }

        // 4) 在原地留下不能种植物的大弹坑：45s 变浅，90s 恢复可种植（使用 QPointer 确保跨局安全）
        if (hostArea) {
            hostArea->setPlantable(false, ":/res/GameRes/images/Plants/DoomShroom/crater20.png");
            QTimer::singleShot(45000, hostArea.data(), [hostArea]() {
                if (hostArea) {
                    hostArea->setPlantable(false, ":/res/GameRes/images/Plants/DoomShroom/crater21.png");
                }
            });
            QTimer::singleShot(90000, hostArea.data(), [hostArea]() {
                if (hostArea) {
                    hostArea->setPlantable(true, "");
                }
            });
        }

        emit Plant::dead();
        deleteLater();
    });
}

DoomShroom::~DoomShroom()
{
}
