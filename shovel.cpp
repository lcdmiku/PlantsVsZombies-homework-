#include "shovel.h"
#include <QCursor>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsScene>
#include<QDebug>
#include<QMimeData>
#include<QDrag>
#include"gamescene.h"

Shovel::Shovel()
    :QGraphicsPixmapItem(QPixmap(":/res/GameRes/images/Shovel.png")),isSelected(false),startPos(738,6)
{
    setFlags(QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemSendsGeometryChanges);
    setAcceptHoverEvents(true);
    setCursor(Qt::PointingHandCursor);

    // 原版铲子底座框（ShovelBank.png 70x72 垫在 Shovel.png 65x70 后面）
    QGraphicsPixmapItem *bank = new QGraphicsPixmapItem(QPixmap(":/res/GameRes/images/ShovelBank.png"), this);
    bank->setFlag(QGraphicsItem::ItemStacksBehindParent, true);
    bank->setPos(-2, -1);
}

void Shovel::mousePressEvent(QGraphicsSceneMouseEvent *ev){
    isSelected = !isSelected;
    GameScene* gamescene = dynamic_cast<GameScene*>(this->scene());
    if(gamescene){
        gamescene->playSoundEffect("qrc:/res/GameRes/audio/shovel.wav");
    }
    else{
        qDebug()<<"can't";
    }

}

Shovel::~Shovel(){

}
void Shovel::mouseMoveEvent(QGraphicsSceneMouseEvent *ev){
    // 检查是否按住左键且移动距离达标
    if (!(ev->buttons() & Qt::LeftButton)) return;

    // 启动拖拽核心代码
    QDrag *drag = new QDrag(scene()->parent());
    QMimeData *mimeData = new QMimeData;

    // 仅传递必要的植物类型数据
    mimeData->setData("shovel/remove", QByteArray::number(static_cast<bool>(true)));

    drag->setMimeData(mimeData);

    // 执行拖拽
    drag->setPixmap(pixmap());
    drag->setHotSpot(QPoint(30,30));
    drag->exec(Qt::CopyAction);

    // 调用父类实现
    QGraphicsItem::mouseMoveEvent(ev);
}
void Shovel::hoverMoveEvent(QGraphicsSceneHoverEvent *ev){


}
