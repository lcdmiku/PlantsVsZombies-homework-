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



void Plant::Attacted(int hurt){
        currentHp -= hurt;
        if(currentHp<=0){
            DealDead();
        }
}

void Plant::DealDead(){
    emit dead();
    isDead = true;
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
