#include "myobj.h"
#include"animate.h"
#include"gamescene.h"
#include<QDebug>
#include<QImageReader>
#include<QMetaMethod>
#include<QHash>

//GIF 帧全局缓存：同一路径只解码一次，所有对象共享（QPixmap 隐式共享，不会复制像素）
std::shared_ptr<const GifFrames> GifFrames::get(const QString& path){
    static QHash<QString, std::shared_ptr<const GifFrames>> cache;
    auto it = cache.constFind(path);
    if(it != cache.constEnd()) return it.value();

    auto data = std::make_shared<GifFrames>();
    QImageReader reader(path);
    while(reader.canRead()){
        QImage img = reader.read();
        if(img.isNull()) break;
        data->frames.push_back(QPixmap::fromImage(img));
        //与 QMovie 一致：读取后 nextImageDelay 为当前帧的显示时长；过小的延时按 20ms 处理，避免空转
        data->delays.push_back(qMax(reader.nextImageDelay(), 20));
    }
    data->loopCount = reader.loopCount();
    if(data->frames.isEmpty()){
        qDebug() << "Failed to load GIF:" << path;
        return nullptr;//加载失败不缓存，便于排查
    }
    cache.insert(path, data);
    return data;
}

MyObject::MyObject(QGraphicsObject *parent,QString objPath,const enum Type type)
    : QGraphicsObject(parent),type(type),CurrentGif(objPath),isDead(false)
{
    //得到scene
    gameScene = dynamic_cast<GameScene*>(this->scene());
    //一般类实例初始化时还没加入场景，所以不能在这时候初始化gamescene,另外写函数
    //启动计时器并连接
    timer = new QTimer();
    connect(timer,&QTimer::timeout,this,[=](){
        //如果没死
        if(!isDead)CheckMeet();
    });//时刻检查碰撞
    connect(timer,&QTimer::timeout,this,[=](){
        setCurrentGif();
        if(!isDead)
        ToCurrentGif();
    });//时刻检查此时情况的gif并更新
    connect(this,&MyObject::GameOver,this,&QGraphicsObject::deleteLater);//游戏结束要delete掉

    timer->start(100);

    //逐帧播放计时器
    frameTimer = new QTimer(this);
    frameTimer->setSingleShot(true);
    connect(frameTimer,&QTimer::timeout,this,&MyObject::advanceFrame);
    //启动动画
    if(!objPath.isEmpty()) startGif(objPath);
}

void MyObject::startGif(const QString& path){
    auto newFrames = GifFrames::get(path);
    gifPath = path;//即使加载失败也记录，避免每 100ms 重复尝试加载
    if(!newFrames) return;

    QSize oldSize = currentPixmap().size();
    frames = newFrames;
    frameIdx = 0;
    loopsDone = 0;
    if(frames->frames[0].size() != oldSize) prepareGeometryChange();
    frameChanged(frameIdx);
    frameTimer->start(frames->delays[0]);
}

void MyObject::advanceFrame(){
    if(!frames) return;
    int next = frameIdx + 1;
    if(next >= frames->frames.size()){
        if(frames->loopCount < 0 || loopsDone < frames->loopCount){
            if(frames->loopCount >= 0) loopsDone++;
            next = 0;
        } else {
            //播放结束，停留在最后一帧（与 QMovie 行为一致）
            emit movieFinished();
            return;
        }
    }
    if(next == frameIdx) return;//单帧图片无需重绘
    if(frames->frames[next].size() != frames->frames[frameIdx].size()) prepareGeometryChange();
    frameIdx = next;
    frameChanged(frameIdx);
    frameTimer->start(frames->delays[frameIdx]);
}

QPixmap MyObject::currentPixmap() const{
    if(!frames) return QPixmap();
    return frames->frames[frameIdx];
}

int MyObject::getFrameCnt(){
    return frames ? frames->frames.size() : 0;
}

GameScene* MyObject::getGameScene(){
    gameScene = dynamic_cast<GameScene*>(this->scene());
    return gameScene;
}
QRectF MyObject::boundingRect() const{
    if(frames){
        const QSize s = frames->frames[frameIdx].size();
        return QRectF(-s.width()/2,-s.height()/2,s.width(),s.height());
    }
    else {
        return QRectF(25,25,50,50);
    }
}

void MyObject::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) {
    Q_UNUSED(option);
    Q_UNUSED(widget);
    //测试代码
    // painter->setPen(Qt::red);
    // painter->drawPath(shape());
    if(frames){
        const QPixmap& pix = frames->frames[frameIdx];
        painter->drawPixmap(-pix.width()/2,-pix.height()/2,pix);
    }
}

void MyObject::frameChanged(int frameNumber){
    Q_UNUSED(frameNumber);
    update(); // 通知场景重绘此图形项
}

void MyObject::CheckMeet(){
    //只有监听了 Meet 信号的对象（僵尸、子弹）才需要做碰撞检测，其余对象跳过以节省大量开销
    static const QMetaMethod meetSignal = QMetaMethod::fromSignal(&MyObject::Meet);
    if(!isSignalConnected(meetSignal) || !scene()) return;
    //检测与Enemy类的碰撞
    const QList<QGraphicsItem*> collisions = collidingItems();
    for (QGraphicsItem* item : collisions) {
        if(isDead || !scene()) break;
        MyObject *obj = dynamic_cast<MyObject*>(item);
        if(obj && obj->type != this->type && !obj->isDead){
            emit MyObject::Meet(obj);
        }
    }
}

void MyObject::changeGif(QString newPath){
    if(gifPath != newPath)//仅当俩者不同时变化，提高效率；
    {
        startGif(newPath);
    }
}

void MyObject::setCurrentGif(){

}

void MyObject::ToCurrentGif(){

     this->changeGif(CurrentGif);
}

MyObject::~MyObject(){
    isDead = true;
    if(timer) timer->stop();
    if(frameTimer) frameTimer->stop();
    emit needToDel();
    disconnect(this);
    // QGraphicsItem 的析构函数会自动将其从场景中移除，无需手动调用 removeItem
    delete timer;
}
void MyObject::GamePause(){
    if(timer->isActive()){
        timer->stop();
    }
    if(frameTimer && frameTimer->isActive()){
        frameTimer->stop();
    }
    Animate(this).pause(AnimationType::All);
}
void MyObject::GameContinue(){
    if(!timer->isActive()){
        timer->start();
    }
    if(frameTimer && frames && frames->frames.size() > 1 && !frameTimer->isActive()){
        frameTimer->start(frames->delays[frameIdx]);
    }
    Animate(this).resume(AnimationType::All);
}
//处理音频
void MyObject::playSoundEffect(const QString& soundPath){
    gameScene = getGameScene();
    if(gameScene){
        gameScene->playSoundEffect(soundPath);
    }
    else{
        qDebug()<<"MyObject can't find the gameScene";
    }
}
