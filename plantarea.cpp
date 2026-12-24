#include "plantarea.h"
#include<QDebug>
#include<QMimeData>
#include<iostream>
#include"gamescene.h"
#include"scaredyshroom.h"

PlantArea::PlantArea(int row,int col,enum LandType landType)
    :MyObject(nullptr),
    width(81),height(94),isEmpty(true),landType(landType),bg(nullptr),Myplant(nullptr)
    ,row(row),col(col),
    plantable(true)
{
   setAcceptHoverEvents(true); // 关键：允许接收悬停事件
    setAcceptDrops(true); // 启用拖放
    dealLandType();
    connect(this,&PlantArea::GameOver,this,&QGraphicsObject::deleteLater);

}
//向外界提供该地植物指针
Plant* PlantArea::getPlant(){
    return Myplant;
}
// 必须实现的虚函数
QRectF PlantArea::boundingRect() const {
    return QRectF(0,0,width,height);
}
void PlantArea::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    if(bg){
        painter->drawPixmap(0,0,bg->pixmap());
    }
    //ce shi
    // painter->setPen(Qt::white);
    // painter->drawRect(this->boundingRect());
 }
//static int sunlightGenerate();
PlantArea::~PlantArea(){
    disconnect(this);
}
//
void PlantArea::dealLandType(){
    bg = new QGraphicsPixmapItem(QPixmap(),this);
    if(landType == LandType::Nomal || landType == LandType::None)return;
    if(landType == LandType::DryLand){
        bg->setPixmap(QPixmap(":/res/GameRes/images/unplantableground.jpg"));
        update();
    }

}
//设置该地方是否能种,以及覆盖物
void PlantArea::setPlantable(bool plantable,QString coverage){
    this->plantable = plantable;
    if(bg)
    {
        bg->setPixmap(QPixmap(coverage));
    }
}

bool PlantArea::plant(enum PlantType plantType){
    Plant *newPlant = nullptr;

    if(checkEmpty() && landType != LandType::DryLand && plantable){
        switch (plantType) {
        case PlantType::PEASHOOTER:
        {
            qDebug()<<"plant pea";
            newPlant = new Peashooter(this);
            break;
        }
        case PlantType::SUNLIGHT:
        {
            qDebug()<<"plant sun";

            newPlant = new SunFlower(this);
            connect(qobject_cast<SunFlower*>(newPlant),&SunFlower::sunlightProduce,this,&PlantArea::sunlightProduced);
            break;
        }
        case PlantType::WALLNUT:
        {
            qDebug()<<"plant nut";

            newPlant = new WallNut(this);
            break;
        }
        case PlantType::CHEERYBOMB:
        {
            qDebug()<<"plant bomb";

            newPlant = new CherryBomb(this);
            break;
        }
        case PlantType::POTATOMINE:
        {
            qDebug()<<"plant potato";

            newPlant = new PotatoMine(this);
            break;
        }
        case PlantType::SNOWPEASHOOTER:
        {
            qDebug()<<"plant snow";

            newPlant = new SnowPeashooter(this);
            break;
        }
        case PlantType::ScaredyShroom:
        {
            newPlant = new ScaredyShroom(this);
            break;
        }
        case PlantType::CHOMPER:
        {
            newPlant = new Chomper(this);
            break;
        }
        case PlantType::REPEATER:
        {
            newPlant = new Repeater(this);
            break;
        }
        case PlantType::PUFFSHROOM:
        {
            newPlant = new PuffShroom(this);
            break;
        }
        case PlantType::SUNSHROOM:
        {
            newPlant = new SunShroom(this);
            connect(qobject_cast<SunShroom*>(newPlant),&SunShroom::sunlightProduce,this,&PlantArea::sunlightProduced);
            break;
        }
        case PlantType::FUMESHROOM:
        {
            newPlant = new FumeShroom(this);
            break;
        }
        case PlantType::ICESHROOM:
        {
            newPlant = new IceShroom(this);
            break;
        }
        case PlantType::DOOMSHROOM:
        {
            newPlant = new DoomShroom(this);
            break;
        }
        default:
            break;
        }
        connect(newPlant,&Plant::dead,this,[=](){
            //当植物消亡时设置为空
            Myplant = nullptr;
            setEmpty(true);
        });
        newPlant->setPos(width/2,height/2);
        connect(this,&PlantArea::GameOver,newPlant,&MyObject::GameOver);

        Myplant = newPlant;
        setEmpty(false);
        // 种植泥土飞溅特效（使用全局共享 GIF 帧，播放一次后自动销毁）
        MyObject *soilFx = new MyObject(this, ":/res/GameRes/images/interface/GrowSoil.gif", Type::Other);
        soilFx->setPos(width / 2.0, height / 2.0 + 24.0);
        soilFx->setZValue(5);
        QTimer::singleShot(450, soilFx, &QObject::deleteLater);
        //播放音效
        playSoundEffect("qrc:/res/GameRes/audio/plant1.wav");
        return true;
    }
    return false;
}


// 拖拽事件
void PlantArea::dropEvent(QGraphicsSceneDragDropEvent *event) {
    //检测数据类型
    if(event->mimeData()->hasFormat("plant/type") && event->mimeData()->hasFormat("plant/cost")){
        event->setAccepted(true);
        int plantInt = event->mimeData()->data("plant/type").toInt();
        int cost = event->mimeData()->data("plant/cost").toInt();


        enum PlantType plantType = static_cast<enum PlantType>(plantInt);
        std::cout<<plantInt<<std::endl;
        if(checkEmpty() && landType != LandType::DryLand )emit needToPlant(cost,plantType);

    }
    //shovel/remove
    if(event->mimeData()->hasFormat("shovel/remove") && Myplant){
        event->setAccepted(true);
        removePlant();
        }
}
//移除植物
bool PlantArea::removePlant(){
    if(Myplant)//避免空指针
    {
        playSoundEffect("qrc:/res/GameRes/audio/seedlift.wav");
        Myplant->DealDead();
        Myplant = nullptr;
        setEmpty(true);
        return true;
    }
    else{
        qDebug()<<metaObject()->className()<<"MyPlant is nullptr";
    }
    return false;
}

void PlantArea::dragEnterEvent(QGraphicsSceneDragDropEvent *event) {
    //检测数据类型
    if(event->mimeData()->hasFormat("plant/type")){
        event->setAccepted(true);

        // qDebug() << "Drag enter";
    }
}

void PlantArea::dragMoveEvent(QGraphicsSceneDragDropEvent *event) {
    //检测数据类型
    if(event->mimeData()->hasFormat("plant/type")){
        event->setAccepted(true);


    }
}
void PlantArea::dragLeaveEvent(QGraphicsSceneDragDropEvent *event) {
    //检测数据类型
    if(event->mimeData()->hasFormat("plant/type")){
        event->setAccepted(true);

        // qDebug() << "Drag leave";
    }
}




