#include "bucketzombie.h"

BucketZombie::BucketZombie()
    :Zombie(":/res/GameRes/images/BucketZombieWalk.gif",ZombieType::BucketZombie,
             ":/res/GameRes/images/BucketZombieAttack.gif",
             550,20,28)//int hp,int speed,int attackpower,
{

}


BucketZombie::~BucketZombie(){

}

QRectF BucketZombie::boundingRect() const {
    // 必须包含完整绘制区域，避免倒地动画左侧超出包围盒留下残影
    return Zombie::boundingRect();
}
//


void BucketZombie::setCurrentGif(){
    Zombie::setCurrentGif();
    if(!attackedPlant){
        CurrentGif = ":/res/GameRes/images/BucketZombieWalk.gif";
    }
}

void BucketZombie::beHeated(int power,enum DieType dieType){
    Zombie::beHeated(power,dieType);
    playSoundEffect("qrc:/res/GameRes/audio/shieldhit.wav");//play hetted sound
}

void BucketZombie::Action(Plant *plant){
    Zombie::attack(plant);
}
