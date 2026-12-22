#include "footballzombie.h"

FootballZombie::FootballZombie()
    :Zombie(":/res/GameRes/images/FootballZombieWalk.gif",ZombieType::FootballZombie,
             ":/res/GameRes/images/FootballZombieAttack.gif",
             600,45,30
             )//int hp,int speed,int attackpower,
{

}


FootballZombie::~FootballZombie(){

}

QRectF FootballZombie::boundingRect() const {
    // 必须包含完整绘制区域，避免倒地动画超出包围盒留下残影
    return Zombie::boundingRect();
}
//


void FootballZombie::setCurrentGif(){
    Zombie::setCurrentGif();
    qreal rate = (double)currentHp / getMaxHp();
    if(rate<0.5)attackingGif = ":/res/GameRes/images/Zombies/FootballZombie/FootballZombieOrnLostAttack.gif";
    if(!attackedPlant){
        if(rate<0.5){
            CurrentGif = ":/res/GameRes/images/Zombies/FootballZombie/FootballZombieOrnLost.gif";
        }
        else {
            CurrentGif = ":/res/GameRes/images/FootballZombieWalk.gif";
        }
    }
}

void FootballZombie::Action(Plant *plant){
    Zombie::attack(plant);
}
