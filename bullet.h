#ifndef BULLET_H
#define BULLET_H
#include"myobj.h"
#include "zombie.h"
#include <QPointer>

class Zombie;
class Plant;
class Bullet : public MyObject
{
    Q_OBJECT
    int power;//子弹威力
    // QTimer *moveTimer;
    int Hz;
    double speed;
    bool useVelocity = false;
    qreal vx = 0.0;
    qreal vy = 0.0;
    bool hasTargetY = false;
    qreal targetY = 0.0;
    qreal verticalSpeed = 0.0;
    QPointer<Plant> lastTorchwood;
    //

public:
    explicit Bullet(QString objPath,int power);

    int getHz(){return Hz;}
    double getSpeed(){return speed;}
    void setSpeed(double s){this->speed = s;}
    void setVelocity(qreal velX, qreal velY){ useVelocity = true; vx = velX; vy = velY; }
    void setTargetY(qreal ty, qreal vSpeed = 300.0){ hasTargetY = true; targetY = ty; verticalSpeed = vSpeed; }
    void setBombGif(QString path){bomb = path;}
    ~Bullet();
    static int bulletNum;
    static int delNum;

protected:
    bool canIgnite = false;
    bool isFirePea = false;
    QString bomb;//子弹打中敌人动画gif路径
    QString bombSound;
    virtual void setCurrentGif(){if(isDead && !bomb.isEmpty())CurrentGif = bomb;}
    virtual void DealZombie(Zombie *zombie);
    virtual void onPassTorchwood(Plant *tw);
    virtual void dealBomb();//处理子弹打中

signals:


};
#endif // BULLET_H
