#include "conezombie.h"

ConeZombie::ConeZombie()
    :Zombie(":/res/GameRes/images/ConeZombieWalk.gif",ZombieType::ConeZombie,
             ":/res/GameRes/images/ConeZombieAttack.gif",
             250,29,20)//int hp,int speed,int attackpower,
{

}


ConeZombie::~ConeZombie(){

}

QRectF ConeZombie::boundingRect() const {
    // 必须包含完整绘制区域，避免倒地动画 (ZombieDie.gif) 左侧超出包围盒留下残影
    return Zombie::boundingRect();
}
//
// 碰撞区域（仅躯干部分）
QPainterPath ConeZombie::shape() const {
    QPainterPath path;
    path.addRect(0,-10,5,80);


    return path;
}

void ConeZombie::setCurrentGif(){
    Zombie::setCurrentGif();
    if(!attackedPlant){
        CurrentGif = ":/res/GameRes/images/ConeZombieWalk.gif";
    }
}

void ConeZombie::Action(Plant *plant){
    Zombie::attack(plant);
}
