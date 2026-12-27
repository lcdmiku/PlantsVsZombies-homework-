#include "card.h"
#include <QPainter>
#include <QGraphicsScene>
#include <QDebug>
#include<QFileInfo>
#include<QMimeData>
#include<QDrag>
#include<QApplication>



Card::Card(QGraphicsObject *parent, QString plantpath)
    : QGraphicsObject(parent),sunlightCost(100),cooldownTime(5000),isReady(true),plantPath(plantpath),isSelectable(true)
{

    // 创建卡片背景
    pixmap = new QGraphicsPixmapItem(QPixmap(":/res/GameRes/images/Card.png"), this);
    pixmap->setPos(0,0);
    pixmap->setFlag(QGraphicsItem::ItemStacksBehindParent, true);

    // 创建植物图像

    plantpix = new QGraphicsPixmapItem(QPixmap(plantpath), pixmap);
    plantpix->setTransformationMode(Qt::SmoothTransformation);
    int card_w = pixmap->pixmap().width();
    int plant_w = plantpix->pixmap().width();
    plantpix->setPos((card_w-plant_w)/2, 25);

    // 启用鼠标事件和悬停事件
    setFlag(QGraphicsItem::ItemIsMovable, false);
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setFlag(QGraphicsItem::ItemSendsGeometryChanges);

    //确认plant
    QString plantName = QFileInfo(plantpath).baseName();

    if(plantName == "Peashooter"){
        plantType = PlantType::PEASHOOTER;
        sunlightCost = 100;
        cooldownTime = 5000;
    }
    else if(plantName == "SunFlower"){
        plantType = PlantType::SUNLIGHT;
        sunlightCost = 50;
        cooldownTime = 5000;
    }
    else if(plantName == "WallNut"){
        plantType = PlantType::WALLNUT;
        sunlightCost = 75;
        cooldownTime = 15000;
    }
    else if(plantName == "CherryBomb"){
        plantType = PlantType::CHEERYBOMB;
        sunlightCost = 200;
        cooldownTime = 20000;
    }
    else if(plantName == "PotatoMine"){
        plantType = PlantType::POTATOMINE;
        sunlightCost = 25;
        cooldownTime = 12000;
    }
    else if(plantName == "SnowPea"){
        plantType = PlantType::SNOWPEASHOOTER;
        sunlightCost = 175;
        cooldownTime = 8000;
    }
    else if(plantName == "ScaredyShroom"){
        plantType = PlantType::ScaredyShroom;
        sunlightCost = 50;
        cooldownTime = 3000;
    }
    else if(plantName == "Chomper"){
        plantType = PlantType::CHOMPER;
        sunlightCost = 150;
        cooldownTime = 7500;
    }
    else if(plantName == "Repeater"){
        plantType = PlantType::REPEATER;
        sunlightCost = 200;
        cooldownTime = 5000;
    }
    else if(plantName == "PuffShroom"){
        plantType = PlantType::PUFFSHROOM;
        sunlightCost = 0;
        cooldownTime = 5000;
    }
    else if(plantName == "SunShroom"){
        plantType = PlantType::SUNSHROOM;
        sunlightCost = 25;
        cooldownTime = 5000;
    }
    else if(plantName == "FumeShroom"){
        plantType = PlantType::FUMESHROOM;
        sunlightCost = 75;
        cooldownTime = 5000;
    }
    else if(plantName == "IceShroom"){
        plantType = PlantType::ICESHROOM;
        sunlightCost = 75;
        cooldownTime = 25000;
    }
    else if(plantName == "DoomShroom"){
        plantType = PlantType::DOOMSHROOM;
        sunlightCost = 125;
        cooldownTime = 35000;
    }
    else if(plantName == "Squash"){
        plantType = PlantType::SQUASH;
        sunlightCost = 50;
        cooldownTime = 25000;
    }
    else if(plantName == "Threepeater"){
        plantType = PlantType::THREEPEATER;
        sunlightCost = 325;
        cooldownTime = 7500;
    }
    else if(plantName == "Jalapeno"){
        plantType = PlantType::JALAPENO;
        sunlightCost = 125;
        cooldownTime = 30000;
    }
    else if(plantName == "Torchwood"){
        plantType = PlantType::TORCHWOOD;
        sunlightCost = 175;
        cooldownTime = 7500;
    }
    else if(plantName == "Spikeweed"){
        plantType = PlantType::SPIKEWEED;
        sunlightCost = 100;
        cooldownTime = 7500;
    }
    else if(plantName == "TallNut"){
        plantType = PlantType::TALLNUT;
        sunlightCost = 125;
        cooldownTime = 20000;
    }
    else if(plantName == "Starfruit"){
        plantType = PlantType::STARFRUIT;
        sunlightCost = 125;
        cooldownTime = 7500;
    }
    else if(plantName == "SplitPea"){
        plantType = PlantType::SPLITPEA;
        sunlightCost = 125;
        cooldownTime = 7500;
    }
    else if(plantName == "Garlic"){
        plantType = PlantType::GARLIC;
        sunlightCost = 50;
        cooldownTime = 7500;
    }
    else if(plantName == "TwinSunflower"){
        plantType = PlantType::TWINSUNFLOWER;
        sunlightCost = 150;
        cooldownTime = 20000;
    }
    else if(plantName == "GatlingPea"){
        plantType = PlantType::GATLINGPEA;
        sunlightCost = 250;
        cooldownTime = 20000;
    }
    else if(plantName == "Spikerock"){
        plantType = PlantType::SPIKEROCK;
        sunlightCost = 125;
        cooldownTime = 20000;
    }
    else if(plantName == "GloomShroom"){
        plantType = PlantType::GLOOMSHROOM;
        sunlightCost = 150;
        cooldownTime = 20000;
    }
    else if(plantName == "HypnoShroom"){
        plantType = PlantType::HYPNOSHROOM;
        sunlightCost = 75;
        cooldownTime = 25000;
    }
    else if(plantName == "LilyPad"){
        plantType = PlantType::LILYPAD;
        sunlightCost = 25;
        cooldownTime = 7500;
    }
    else if(plantName == "TangleKlep"){
        plantType = PlantType::TANGLEKELP;
        sunlightCost = 25;
        cooldownTime = 25000;
    }
    else if(plantName == "SeaShroom"){
        plantType = PlantType::SEASHROOM;
        sunlightCost = 0;
        cooldownTime = 15000;
    }
    else {
        plantType = PlantType::PEASHOOTER;
    }

    //创建价格文本
    sunlightText = new QGraphicsSimpleTextItem(pixmap);
    sunlightText->setText(QString::number(sunlightCost));
    sunlightText->setFont(QFont("Arial", 20, QFont::Bold));
    sunlightText->setBrush(Qt::black);
    sunlightText->setPos(15,108);
}

QRectF Card::boundingRect() const {
    return pixmap->mapRectToParent(pixmap->boundingRect());
}

void Card::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);

    // 如果冷却中、不可选择或阳光不足，绘制半透明暗罩和冷却进度
    if (!isReady || !isSelectable || !isAffordable) {
        int density = (!isSelectable || !isAffordable) ? 115 : 55;
        painter->fillRect(boundingRect(), QColor(0, 0, 0, density));
        if(!isReady)
        {
            qreal progress = m_cooldownProgress;
            QRectF barRect(
                boundingRect().left(),
                boundingRect().top(),
                boundingRect().width(),
                boundingRect().height() * progress
                );
            painter->fillRect(barRect, QColor(0, 0, 0, 100));
        }
    }

}

void Card::CoolDown(){
    isReady = false;
    // 创建冷却进度动画
    QPropertyAnimation *cooldownAnim = new QPropertyAnimation(this, "cooldownProgress");
    cooldownAnim->setDuration(cooldownTime);
    cooldownAnim->setStartValue(1.0); // 100%
    cooldownAnim->setEndValue(0.0);   // 0%

    connect(cooldownAnim, &QPropertyAnimation::finished, this, [this]() {
        isReady = true; // 冷却完成
        update();
    });

    cooldownAnim->start(QAbstractAnimation::DeleteWhenStopped);
}

Card::~Card() {

}

//拖拽种植
void Card::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    //当isready==false时不响应
    if (event->button() == Qt::LeftButton && isReady && isSelectable) {
        m_dragStartPosition = event->scenePos();
        emit cardPress(this);//发送点击消息
        QGraphicsObject::mousePressEvent(event);
    }
}

void Card::mouseMoveEvent(QGraphicsSceneMouseEvent *event) {
    // 非战斗阶段或冷却中/阳光不足时禁止拖出
    if (!isDraggable || !(event->buttons() & Qt::LeftButton) || !IsReady() || !isSelectable || !isAffordable) return;
    if ((event->pos() - m_dragStartPosition).manhattanLength() < QApplication::startDragDistance()) return;

    // 启动拖拽核心代码
    QDrag *drag = new QDrag(scene()->parent());
    QMimeData *mimeData = new QMimeData;

    // 仅传递必要的植物类型数据
    mimeData->setData("plant/type", QByteArray::number(static_cast<int>(plantType)));
    mimeData->setData("plant/cost",QByteArray::number(sunlightCost));
    drag->setMimeData(mimeData);

    // 执行拖拽
    drag->setPixmap(plantpix->pixmap());
    drag->setHotSpot(QPoint(30,30));
    drag->exec(Qt::CopyAction);

    // 调用父类实现
    QGraphicsObject::mouseMoveEvent(event);
}





