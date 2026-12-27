#include "duckytubezombie.h"

DuckyTubeZombie::DuckyTubeZombie()
    : Zombie(":/res/GameRes/images/Zombies/DuckyTubeZombie1/Walk1.gif",
             ZombieType::DuckyTubeZombie,
             ":/res/GameRes/images/Zombies/DuckyTubeZombie1/Attack.gif",
             160, 24, 15)
{
}

void DuckyTubeZombie::setCurrentGif()
{
    if (!attackedPlant) {
        const double rate = static_cast<double>(currentHp) / getMaxHp();
        if (rate > 0.35) {
            CurrentGif = ":/res/GameRes/images/Zombies/DuckyTubeZombie1/Walk1.gif";
        } else {
            CurrentGif = ":/res/GameRes/images/Zombies/DuckyTubeZombie1/Walk2.gif";
        }
    }
    Zombie::setCurrentGif();
}

void DuckyTubeZombie::Action(Plant *plant)
{
    Zombie::attack(plant);
}

DuckyTubeZombie::~DuckyTubeZombie()
{
}
