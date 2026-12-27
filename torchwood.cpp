#include "torchwood.h"
#include "gamescene.h"

Torchwood::Torchwood(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/Torchwood/Torchwood.gif", 100)
{
    Torchwood::plantAction();
}

void Torchwood::plantAction()
{
    if (GameScene *gs = getGameScene()) {
        gs->registerTorchwood(this);
    }
}

Torchwood::~Torchwood()
{
}
