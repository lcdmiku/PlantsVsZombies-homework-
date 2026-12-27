#include "snowpea.h"

SnowPea::SnowPea(QString objPath,int power)
    :Bullet(objPath,power)
{

}
void SnowPea::DealZombie(Zombie *zombie){
    Bullet::DealZombie(zombie);
    if (!isThawed) {
        zombie->setSpeed(0.25,1500);
    }
}

void SnowPea::onPassTorchwood(Plant *tw){
    if (!isThawed) {
        // 原版机制：寒冰豌豆第一次穿过火炬树桩会融化为普通豌豆（若前方还有第二个火炬可再点燃）
        isThawed = true;
        canIgnite = true;
        CurrentGif = ":/res/GameRes/images/Plants/PB00.gif";
        ToCurrentGif();
        return;
    }
    Bullet::onPassTorchwood(tw);
}
