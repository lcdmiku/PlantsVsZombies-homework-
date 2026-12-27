#include "snorkelzombie.h"

SnorkelZombie::SnorkelZombie()
    : Zombie(":/res/GameRes/images/Zombies/SnorkelZombie/Walk2.gif",
             ZombieType::SnorkelZombie,
             ":/res/GameRes/images/Zombies/SnorkelZombie/Attack.gif",
             200, 26, 15)
{
}

void SnorkelZombie::setCurrentGif()
{
    if (!attackedPlant) {
        CurrentGif = ":/res/GameRes/images/Zombies/SnorkelZombie/Walk2.gif";
    }
    Zombie::setCurrentGif();
}

void SnorkelZombie::Action(Plant *plant)
{
    Zombie::attack(plant);
}

SnorkelZombie::~SnorkelZombie()
{
}
