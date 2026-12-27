#include "zombie.h"
#include"animate.h"
#include"coordinate.h"
#include"gamescene.h"
#include"lilypad.h"
#include<QLineF>
#include<QGraphicsItem>
#include<QPropertyAnimation>
#include<QRandomGenerator>
#include<QTimer>
#include<QTransform>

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
        if(!hypnotized && this->pos().x() < 50 && !isDead){
            emit zombieSuccess();
            isDead = true; // 防止重复触发
        }
    });
    IfwinTimer->start(100);

    //攻击
    connect(zombieAttackTimer,&QTimer::timeout,this,[=](){
        if(attackedPlant)
        {
            QPointer<Plant> targetPlant = attackedPlant;
            targetPlant->Attacted(attackPower);
            //播放啃食音效
            playSoundEffect("qrc:/res/GameRes/audio/chompsoft.wav");
            if (targetPlant && !isDead) {
                targetPlant->onBittenBy(this);
            }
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
    if(hypnoTimer && hypnoTimer->isActive()){
        hypnoTimerWasActive = true;
        hypnoTimer->stop();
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
    if(hypnoTimer && hypnoTimerWasActive && !isDead && hypnotized){
        hypnoTimerWasActive = false;
        hypnoTimer->start();
    }
}

void Zombie::attack(Plant *plant){
    if(!plant || plant->isWalkThrough() || isDiverting || hypnotized) return;
    // 若睡莲上方正承载着其他植物，僵尸优先啃食上层植物而非睡莲底座
    if (auto *lp = dynamic_cast<LilyPad*>(plant)) {
        if (lp->isProtected()) return;
    }
    //如果没有正在攻击的植物，然后来信号了
    if(!attackedPlant){
        attackedPlant = plant;//弱指针管理
        this->stopMoving();
        connect(attackedPlant,&Plant::dead,this,[=](){
            if(zombieAttackTimer) zombieAttackTimer->stop();
            if(scene() && !isDiverting && !isDead && !hypnotized) this->continueMoving();
        });
        //启动定时器
        zombieAttackTimer->start(1000);
    }

}

void Zombie::divertLane(){
    if(isDead || isDiverting) return;
    isDiverting = true;
    if(zombieAttackTimer) zombieAttackTimer->stop();
    attackedPlant = nullptr;
    stopMoving();

    GameScene *gs = getGameScene();
    const int curRow = gs ? gs->rowAtY(y()) : Coordinate().getRow(y());
    const int maxRow = gs ? (gs->rowCount() - 1) : 4;
    const qreal rh = gs ? gs->rowHeight() : 94.0;
    const bool myWater = gs && gs->isWaterRow(curRow);

    // 优先只换到同类型地形（陆地不入水，水路不上岸）
    QList<int> validDeltas;
    if (curRow > 0 && (!gs || gs->isWaterRow(curRow - 1) == myWater)) validDeltas.append(-1);
    if (curRow < maxRow && (!gs || gs->isWaterRow(curRow + 1) == myWater)) validDeltas.append(1);
    int deltaRow = 0;
    if (!validDeltas.isEmpty()) {
        deltaRow = validDeltas[QRandomGenerator::global()->bounded(validDeltas.size())];
    }

    auto *shiftAnim = new QPropertyAnimation(this, "pos", this);
    shiftAnim->setDuration(420);
    shiftAnim->setStartValue(pos());
    shiftAnim->setEndValue(QPointF(x(), y() + deltaRow * rh));
    shiftAnim->setEasingCurve(QEasingCurve::InOutQuad);
    connect(shiftAnim, &QPropertyAnimation::finished, this, [this]() {
        isDiverting = false;
        if (!isDead && !isFrozen) {
            continueMoving();
        }
    });
    shiftAnim->start(QAbstractAnimation::DeleteWhenStopped);
}

void Zombie::hypnotize(){
    if(isDead || hypnotized) return;
    hypnotized = true;
    isDiverting = false;
    if(zombieAttackTimer) zombieAttackTimer->stop();
    attackedPlant = nullptr;
    stopMoving();

    // 策反后不再计入敌方剩余僵尸数，避免最后一只被魅惑导致无法通关
    decrementZombieNum(true);

    // 水平镜像翻转面向右侧，并染成梦幻粉紫色
    setTransform(QTransform::fromScale(-1.0, 1.0));
    if(hitEffect){
        hitEffect->setColor(QColor(215, 70, 235));
        hitEffect->setStrength(0.45);
        hitEffect->setEnabled(true);
    }

    hypnoTimer = new QTimer(this);
    hypnoBiteCooldown = 0;
    connect(hypnoTimer, &QTimer::timeout, this, [this]() {
        if (isDead) {
            hypnoTimer->stop();
            return;
        }
        if (x() > 1120.0) {
            isDead = true;
            hypnoTimer->stop();
            deleteLater();
            return;
        }

        GameScene *gs = getGameScene();
        Zombie *enemy = nullptr;
        if (gs) {
            qreal bestDist = 1e9;
            for (Zombie *z : gs->getZombies()) {
                if (!z || z == this || z->IsDead() || z->isHypnotized()) continue;
                const qreal dx = z->x() - x();
                if (dx >= -30.0 && dx <= 55.0 && qAbs(z->y() - y()) <= 55.0) {
                    const qreal d = qAbs(dx);
                    if (d < bestDist) {
                        bestDist = d;
                        enemy = z;
                    }
                }
            }
        }

        if (enemy) {
            CurrentGif = attackingGif;
            ToCurrentGif();
            hypnoBiteCooldown += 120;
            if (hypnoBiteCooldown >= 500) {
                hypnoBiteCooldown = 0;
                playSoundEffect("qrc:/res/GameRes/audio/chompsoft.wav");
                // 友军僵尸与敌军互咬拼杀（友军攻势稍猛，铁桶/橄榄球可单挑数只普通僵尸）
                const int enemyAtk = enemy->getAttackPower();
                enemy->beHeated(qMax(25, attackPower * 2), DieType::Normal);
                if (!isDead) {
                    beHeated(qMax(15, enemyAtk), DieType::Normal);
                }
            }
        } else {
            hypnoBiteCooldown = 0;
            setX(x() + qMax(18.0, speed) * 0.12);
        }
    });
    hypnoTimer->start(120);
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
            if(isDead || !hitEffect) return;
            if(hypnotized){
                hitEffect->setColor(QColor(215, 70, 235));
                hitEffect->setStrength(0.45);
                hitEffect->setEnabled(true);
            } else if(!slowEffect){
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
    if(zombieAttackTimer) zombieAttackTimer->stop();
    if(hypnoTimer) hypnoTimer->stop();
    if(hitEffect) hitEffect->setEnabled(false);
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
