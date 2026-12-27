#ifndef MYOBJECT_H
#define MYOBJECT_H

#include<QMovie>
#include <QGraphicsObject>
#include<QPainter>
#include <QRandomGenerator>
#include<QPropertyAnimation>
#include<QTimer>
#include<QGraphicsScene>
#include<memory>
class GameScene;

class Animate;

//同一路径的 GIF 在所有对象间共享解码后的帧，避免每个实例各自解码、缓存一份
struct GifFrames
{
    QVector<QPixmap> frames;
    QVector<int> delays;//每帧显示时长 ms
    int loopCount = 0;//与 QMovie::loopCount 含义一致：-1 无限循环，0 播放一次
    static std::shared_ptr<const GifFrames> get(const QString& path);//带全局缓存
};

enum class Type{
    PLANT,
    ZOMBIE,
    Bullet,
    Mower,
    Bg,
    Dominator,
    Other
};
enum class ZombieType{

    NormalZombie,
    ScreenZombie,
    BucketZombie,
    ConeZombie,
    FootballZombie,
    Zomboni,
    DuckyTubeZombie,
    SnorkelZombie,
    DolphinRiderZombie,
    None,
};

enum class DieType{

    Normal,
    CherryBOMB,
    None,
};
enum class Direction{

    Up,
    Down,
    Left,
    Right,
    None,
};

class MyObject : public QGraphicsObject
{
    Q_OBJECT
    //共享帧动画播放状态（替代每个对象独立的 QMovie）
    std::shared_ptr<const GifFrames> frames;
    QString gifPath;
    int frameIdx = 0;
    int loopsDone = 0;
    QTimer *frameTimer;
    void startGif(const QString& path);
    void advanceFrame();
    QPixmap currentPixmap() const;
    //用来时刻进行碰撞检查



public:
    explicit MyObject(QGraphicsObject *parent,QString objPath = "",const enum Type type = Type::Other);
    // 必须实现的虚函数
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    //static int sunlightGenerate();
    enum Type getObjType(){return type;}
    bool IsDead(){return isDead;}
    //处理音效
    //播放短时音效
    void playSoundEffect(const QString& soundPath);
    ~MyObject();

protected:
    GameScene* gameScene;
    GameScene* getGameScene();//得到场景数据函数
    const enum Type type;
    const QString objPath;
    QString CurrentGif;
    bool isDead;//判断是否死亡
    int getFrameCnt();
    //
    void ToCurrentGif();

    void CheckMeet();
    void changeGif(QString newPath);
    virtual void setCurrentGif();//设计各种情况的图片gif,或许可以利用来进行类继承
    void setGif(QString newPath);//
    QTimer *timer;
signals:
    void Meet(MyObject *Meeter);
    void movieFinished();
    void GameOver();
    void needToDel();
public slots:
    virtual void GamePause();
    virtual void GameContinue();

protected slots:
    virtual void frameChanged(int frameNumber);

};

#endif // MYOBJECT_H
