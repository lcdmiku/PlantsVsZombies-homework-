#include "plantarea.h"
#include<QDebug>
#include<QMimeData>
#include<iostream>
#include"gamescene.h"
#include"scaredyshroom.h"

PlantArea::PlantArea(int row,int col,enum LandType landType, int cellHeight)
    :MyObject(nullptr),
    width(81),height(cellHeight),isEmpty(true),landType(landType),bg(nullptr),Myplant(nullptr),lilyPad(nullptr)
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

bool PlantArea::canPlant(enum PlantType plantType) const {
    if (!plantable || landType == LandType::DryLand) return false;
    const bool isWaterOnly = (plantType == PlantType::LILYPAD ||
                              plantType == PlantType::TANGLEKELP ||
                              plantType == PlantType::SEASHROOM);
    if (landType == LandType::Water) {
        if (!lilyPad) {
            // 空水面只能种睡莲（以及后续纯水生植物）
            return isEmpty && isWaterOnly;
        }
        // 睡莲上只能叠种普通陆地植物（不可叠种睡莲/地刺/地刺王）
        if (isWaterOnly || plantType == PlantType::SPIKEWEED || plantType == PlantType::SPIKEROCK) {
            return false;
        }
        return isEmpty;
    }
    // 普通草坪不能种纯水生植物
    if (isWaterOnly) return false;
    return isEmpty;
}

bool PlantArea::plant(enum PlantType plantType){
    if (!canPlant(plantType)) return false;

    // 1) 水面铺设睡莲底座：不占用 Myplant，允许继续在其上叠种陆地植物
    if (plantType == PlantType::LILYPAD) {
        auto *pad = new LilyPad(this);
        pad->setPos(width / 2.0, height / 2.0 + 16.0);
        pad->setZValue(1);
        connect(pad, &Plant::dead, this, [this]() {
            lilyPad = nullptr;
            // 若睡莲意外消失，其上植物一并落水消失
            if (Myplant) {
                Myplant->DealDead();
                Myplant = nullptr;
                setEmpty(true);
            }
        });
        connect(this, &PlantArea::GameOver, pad, &MyObject::GameOver);
        lilyPad = pad;
        playSoundEffect("qrc:/res/GameRes/audio/plant1.wav");
        return true;
    }

    Plant *newPlant = nullptr;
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
        case PlantType::SQUASH:
        {
            newPlant = new Squash(this);
            break;
        }
        case PlantType::THREEPEATER:
        {
            newPlant = new Threepeater(this);
            break;
        }
        case PlantType::JALAPENO:
        {
            newPlant = new Jalapeno(this);
            break;
        }
        case PlantType::TORCHWOOD:
        {
            newPlant = new Torchwood(this);
            break;
        }
        case PlantType::SPIKEWEED:
        {
            newPlant = new Spikeweed(this);
            break;
        }
        case PlantType::TALLNUT:
        {
            newPlant = new TallNut(this);
            break;
        }
        case PlantType::STARFRUIT:
        {
            newPlant = new Starfruit(this);
            break;
        }
        case PlantType::SPLITPEA:
        {
            newPlant = new SplitPea(this);
            break;
        }
        case PlantType::GARLIC:
        {
            newPlant = new Garlic(this);
            break;
        }
        case PlantType::TWINSUNFLOWER:
        {
            newPlant = new TwinSunflower(this);
            connect(qobject_cast<TwinSunflower*>(newPlant),&TwinSunflower::sunlightProduce,this,&PlantArea::sunlightProduced);
            break;
        }
        case PlantType::GATLINGPEA:
        {
            newPlant = new GatlingPea(this);
            break;
        }
        case PlantType::SPIKEROCK:
        {
            newPlant = new Spikerock(this);
            break;
        }
        case PlantType::GLOOMSHROOM:
        {
            newPlant = new GloomShroom(this);
            break;
        }
        case PlantType::HYPNOSHROOM:
        {
            newPlant = new HypnoShroom(this);
            break;
        }
        case PlantType::TANGLEKELP:
        {
            newPlant = new TangleKelp(this);
            break;
        }
        case PlantType::SEASHROOM:
        {
            newPlant = new SeaShroom(this);
            break;
        }
        default:
            break;
        }
        if (!newPlant) return false;
        connect(newPlant,&Plant::dead,this,[=](){
            //当植物消亡时设置为空，并解除睡莲保护
            Myplant = nullptr;
            setEmpty(true);
            if (lilyPad) {
                lilyPad->setProtected(false);
            }
        });
        newPlant->setPos(width/2, height/2 - (lilyPad ? 6.0 : 0.0));
        if (lilyPad) {
            newPlant->setZValue(3);
            lilyPad->setProtected(true);
        }
        connect(this,&PlantArea::GameOver,newPlant,&MyObject::GameOver);

        Myplant = newPlant;
        setEmpty(false);
        // 种植泥土飞溅特效（水面睡莲上不播泥土飞溅）
        if (landType != LandType::Water) {
            MyObject *soilFx = new MyObject(this, ":/res/GameRes/images/interface/GrowSoil.gif", Type::Other);
            soilFx->setPos(width / 2.0, height / 2.0 + 24.0);
            soilFx->setZValue(5);
            QTimer::singleShot(450, soilFx, &QObject::deleteLater);
        }
        //播放音效
        playSoundEffect("qrc:/res/GameRes/audio/plant1.wav");
        return true;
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
        if(canPlant(plantType)) emit needToPlant(cost,plantType);

    }
    //shovel/remove
    if(event->mimeData()->hasFormat("shovel/remove") && (Myplant || lilyPad)){
        event->setAccepted(true);
        removePlant();
    }
}
//移除植物（先铲上层植物，再铲睡莲底座）
bool PlantArea::removePlant(){
    if(Myplant)//避免空指针
    {
        playSoundEffect("qrc:/res/GameRes/audio/seedlift.wav");
        Myplant->DealDead();
        Myplant = nullptr;
        setEmpty(true);
        if (lilyPad) lilyPad->setProtected(false);
        return true;
    }
    if(lilyPad)
    {
        playSoundEffect("qrc:/res/GameRes/audio/seedlift.wav");
        lilyPad->setProtected(false);
        lilyPad->DealDead();
        lilyPad = nullptr;
        return true;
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




