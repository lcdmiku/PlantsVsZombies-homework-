#include "garlic.h"
#include "zombie.h"
#include "zomboni.h"

Garlic::Garlic(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/Garlic/Garlic.gif", 240)
{
}

void Garlic::onBittenBy(Zombie *zombie)
{
    if (!zombie || zombie->IsDead()) return;
    // 原版机制：冰车不会被大蒜熏走
    if (dynamic_cast<Zomboni*>(zombie)) return;
    zombie->divertLane();
}

void Garlic::setCurrentGif()
{
    const double rate = static_cast<double>(currentHp) / getMaxHp();
    if (rate < 0.33) {
        CurrentGif = ":/res/GameRes/images/Plants/Garlic/Garlic_body3.gif";
    } else if (rate < 0.66) {
        CurrentGif = ":/res/GameRes/images/Plants/Garlic/Garlic_body2.gif";
    } else {
        CurrentGif = ":/res/GameRes/images/Plants/Garlic/Garlic.gif";
    }
}

void Garlic::plantAction()
{
}

Garlic::~Garlic()
{
}
