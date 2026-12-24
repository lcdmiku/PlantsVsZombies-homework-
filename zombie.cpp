#include "zombie.h"
#include"animate.h"
#include<QLineF>
#include<QGraphicsItem>
#include<QTimer>

int Zombie::zombieNum = 0;
Zombie::Zombie(QString objPath,
               enum ZombieType zombieType,QString attackingGif,int hp,int speed,int attackpower)
    :MyObject(nullptr,objPath,Type::ZOMBIE),
    hp(hp),speed(speed),CurrentSpeedRate(1),attackPower(attackpower),attackingGif(attackingGif),zombieType(zombieType),
    Hz(30),movable(true),slowEffect(0)//81,94
{
    //每生成一个僵尸，zombieNum++
    zombieNum++;

    currentHp = hp;
    attackedPlant = nullptr;
    zombieAttackTimer = new QTimer(this);
    IfwinTimer = new QTimer(this);
    //
    hitEffect = new QGraphicsColorizeEffect(this);
    hitEffect->setColor(Qt::red);  // 设置为红色
    hitEffect->setStrength(0.0);
    // 默认关闭滤镜，避免每个僵尸每帧都走昂贵的 CPU 离屏像素着色
    hitEffect->setEnabled(false);
    setGraphicsEffect(hitEffect);




    setPos(startPos);

    //与植物相撞发生
    connect(this,&MyObject::Meet,this,[=](MyObject *obj){
        Plant *plant = dynamic_cast<Plant*>(obj);
        if(plant && plant->getObjType() == Type::PLANT)
        Action(plant);
    });
    
    //检测是否到达左侧阈值
    connect(IfwinTimer,&QTimer::timeout,this,[=](){
        if(this->pos().x() < 50 && !isDead){
            emit zombieSuccess();
            isDead = true; // 防止重复触发
        }
    });
    IfwinTimer->start(100);

    //攻击
    connect(zombieAttackTimer,&QTimer::timeout,this,[=](){
        if(attackedPlant)
        {
            attackedPlant->Attacted(attackPower);
            //播放啃食音效
            playSoundEffect("qrc:/res/GameRes/audio/chompsoft.wav");

        }

    });
    //同步计时器 ms

}



Zombie::~Zombie(){
    //若僵尸在未走完死亡流程前被强制销毁（如中途退出关卡），补扣计数但不触发胜利信号
    decrementZombieNum(false);
}

void Zombie::decrementZombieNum(bool emitSignal){
    if(countedDead) return;
    countedDead = true;
    if(zombieNum > 0) zombieNum--;
    if(emitSignal && zombieNum == 0) emit noZombie(this->pos());
}

void Zombie::GamePause(){
    MyObject::GamePause();
    if(zombieAttackTimer && zombieAttackTimer->isActive()){
        attackTimerWasActive = true;
        zombieAttackTimer->stop();
    }
    if(IfwinTimer && IfwinTimer->isActive()){
        winTimerWasActive = true;
        IfwinTimer->stop();
    }
}

void Zombie::GameContinue(){
    MyObject::GameContinue();
    if(zombieAttackTimer && attackTimerWasActive && !isDead && attackedPlant){
        attackTimerWasActive = false;
        zombieAttackTimer->start();
    }
    if(IfwinTimer && winTimerWasActive && !isDead){
        winTimerWasActive = false;
        IfwinTimer->start();
    }
}

void Zombie::attack(Plant *plant){
    //如果没有正在攻击的植物，然后来信号了
    if(!attackedPlant){
        attackedPlant = plant;//弱指针管理
        this->stopMoving();
        connect(attackedPlant,&Plant::dead,this,[=](){
            zombieAttackTimer->stop();
            this->continueMoving();
        });
        //启动定时器
        zombieAttackTimer->start(1000);
    }

}

void Zombie::setCurrentGif(){
    if(attackedPlant)CurrentGif = attackingGif;
}
void Zombie::stopMoving() {
    movable = false;
    Animate(this).stop(AnimationType::Move);

}

void Zombie::continueMoving() {
    movable = true;
    Animate(this).speed(AnimationType::Move,speed).move(QPointF(-1800,0));
}


QPainterPath Zombie::shape() const {
    QPainterPath path;
    path.addRect(-20,-10,5,80);


    return path;
}

void Zombie::beHeated(int power,enum DieType dieType){
    //设置power
    currentHp -= power;
    if(currentHp <= 0 && !isDead){
        emit dead();
        stopMoving();
        isDead = true;
        dealDead(dieType);
    }
    else if(!isDead){
        hitEffect->setColor(slowEffect ? Qt::blue : Qt::red);
        hitEffect->setStrength(0.7);
        hitEffect->setEnabled(true);
        QTimer::singleShot(100,this,[=](){
            if(!slowEffect){
                hitEffect->setStrength(0.0);
                hitEffect->setEnabled(false);
            } else {
                hitEffect->setColor(Qt::blue);
                hitEffect->setStrength(0.45);
            }
        });
    }
}

void Zombie::dealDead(enum DieType dieType){
    hitEffect->setEnabled(false);
    if(dieType == DieType::CherryBOMB)
    {
        changeGif(":/res/GameRes/images/Burn.gif");
        QMetaObject::Connection Conn;
        Conn = connect(this,&MyObject::movieFinished,this,[=](){
            disconnect(Conn);
            deleteLater();
        });
        // 兜底定时删除，防止 Burn.gif 循环播放导致死亡对象永远残留
        QTimer::singleShot(2500, this, &QObject::deleteLater);
        decrementZombieNum(true);
    }
    else {
        QString deadGif = ":/res/GameRes/images/ZombieDie.gif";

        switch (this->zombieType) {
        case ZombieType::FootballZombie:
        {
            deadGif = ":/res/GameRes/images/FootballZombieDie.gif";
            break;
        }
        default:
            break;
        }
        changeGif(deadGif);
        // 掉头动画复用共享 GifFrames 的 MyObject，避免每个死僵尸创建 QMovie(CacheAll) 且随父对象干净移除
        MyObject *headFx = new MyObject(this, ":/res/GameRes/images/ZombieHead.gif", Type::Other);
        headFx->setPos(0, -10);
        headFx->setZValue(1);
        // 定时结束死亡动画并清理残影
        QTimer::singleShot(1800, this, [=](){
            decrementZombieNum(true);
            if (scene()) scene()->removeItem(this);
            deleteLater();
        });
    }
}



void Zombie::setSpeed(double rate,int duration){
    if(slowEffect == 0 && rate < 1.0){
        playSoundEffect("qrc:/res/GameRes/audio/frozen.wav");
    }
    CurrentSpeedRate = rate;
    if(movable)Animate(this).speed(AnimationType::Move,CurrentSpeedRate * speed).move(QPointF(-900,0));
    slowEffect++;
    hitEffect->setColor(Qt::blue);
    hitEffect->setStrength(0.45);
    hitEffect->setEnabled(true);
    QTimer::singleShot(duration,this,[=](){
        slowEffect--;
        if(!slowEffect && !isFrozen)
        {
            CurrentSpeedRate = 1;
            if(movable)Animate(this).speed(AnimationType::Move,CurrentSpeedRate * speed).move(QPointF(-900,0));
            hitEffect->setStrength(0.0);
            hitEffect->setColor(Qt::red);
            hitEffect->setEnabled(false);
        }
    });

}

void Zombie::freeze(int freezeMs, int slowAfterMs){
    if(isDead) return;
    isFrozen = true;
    // 完全停止移动与啃食
    stopMoving();
    if(zombieAttackTimer && zombieAttackTimer->isActive()){
        zombieAttackTimer->stop();
    }
    hitEffect->setColor(QColor(80, 180, 255));
    hitEffect->setStrength(0.65);
    hitEffect->setEnabled(true);

    // 脚底覆盖原版 icetrap.png 冰块
    if(!iceTrapItem){
        QPixmap trapPix(":/res/GameRes/images/Plants/IceShroom/icetrap.png");
        if(!trapPix.isNull()){
            iceTrapItem = new QGraphicsPixmapItem(trapPix, this);
            iceTrapItem->setPos(-trapPix.width() / 2.0, 20.0);
            iceTrapItem->setZValue(2);
        }
    } else {
        iceTrapItem->show();
    }

    QTimer::singleShot(freezeMs, this, [this, slowAfterMs](){
        if(isDead) return;
        isFrozen = false;
        if(iceTrapItem) iceTrapItem->hide();
        if(attackedPlant){
            if(zombieAttackTimer) zombieAttackTimer->start(1000);
        } else {
            continueMoving();
        }
        // 解冻后附加寒冰减速
        setSpeed(0.5, slowAfterMs);
    });
}

void Zombie::setSlow(bool slow) {
    if (isSlowed == slow) return; // 状态未改变，直接返回
    isSlowed = slow;
    if (isSlowed) {
        speed = speed * 0.8; // 减速20%
    } else {
        speed = speed / 0.8; // 恢复速度
    }
    // 更新动画速度
    if (movable) {
        Animate(this).speed(AnimationType::Move, CurrentSpeedRate * speed).move(QPointF(-900, 0));
    }
}

//81 94
void Zombie::changeRow(enum Direction dir){

}
