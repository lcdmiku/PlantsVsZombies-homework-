#include "hypnoshroom.h"
#include "zombie.h"
#include "zomboni.h"

HypnoShroom::HypnoShroom(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/HypnoShroom/HypnoShroom.gif", 100)
{
}

void HypnoShroom::onBittenBy(Zombie *zombie)
{
    if (isDead || !zombie || zombie->IsDead() || zombie->isHypnotized()) return;
    // 冰车 Boss 免疫魅惑
    if (dynamic_cast<Zomboni*>(zombie)) return;

    zombie->hypnotize();
    DealDead();
}

void HypnoShroom::plantAction()
{
}

HypnoShroom::~HypnoShroom()
{
}
