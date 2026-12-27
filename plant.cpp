#include "plant.h"
#include"shop.h"
#include"sunlight.h"

Plant::Plant(QGraphicsObject *parent,QString objPath,int duration)
    :MyObject(parent,objPath,Type::PLANT),hp(duration),m_detectArea(nullptr),m_detectTimer(nullptr),
    bulletPowerRate(1.0),bulletSpeedRate(1.0)
{
    currentHp = hp;
}

Plant::~Plant(){

}



QPainterPath Plant::shape() const {
    QPainterPath path;
    path.addRect(-20.0, -20.0, 40.0, 40.0);
    return path;
}

void Plant::Attacted(int hurt){
    if(isDead) return;
    currentHp -= hurt;
    if(currentHp<=0){
        DealDead();
    }
}

void Plant::DealDead(){
    if(isDead) return;
    isDead = true;
    if(m_detectTimer) m_detectTimer->stop();
    emit dead();
    this->deleteLater();
}

void Plant::GamePause(){
    MyObject::GamePause();
    if(m_detectTimer && m_detectTimer->isActive()){
        detectTimerWasActive = true;
        m_detectTimer->stop();
    }
}

void Plant::GameContinue(){
    MyObject::GameContinue();
    if(m_detectTimer && detectTimerWasActive && !isDead){
        detectTimerWasActive = false;
        m_detectTimer->start();
    }
}
