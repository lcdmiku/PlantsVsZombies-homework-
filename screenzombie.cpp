#include "screenzombie.h"
#include<QDebug>

ScreenZombie::ScreenZombie()
    :Zombie(":/res/GameRes/images/ScreenZombieWalk.gif",ZombieType::ScreenZombie,
             ":/res/GameRes/images/ScreenZombieAttack.gif",
             350,29,30
             )//int hp,int speed,int attackpower,
{

}


ScreenZombie::~ScreenZombie(){

}

QRectF ScreenZombie::boundingRect() const {
    // 必须包含完整绘制区域，避免倒地动画左侧超出包围盒留下残影
    return Zombie::boundingRect();
}
//


void ScreenZombie::setCurrentGif(){
    Zombie::setCurrentGif();
    if(!attackedPlant){
            CurrentGif = ":/res/GameRes/images/ScreenZombieWalk.gif";
    }
}

void ScreenZombie::beHeated(int power,enum DieType dieType){
    Zombie::beHeated(power,dieType);
    playSoundEffect("qrc:/res/GameRes/audio/shieldhit2.wav");
}

void ScreenZombie::Action(Plant *plant){
    Zombie::attack(plant);
}
