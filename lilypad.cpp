#include "lilypad.h"

LilyPad::LilyPad(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/LilyPad/LilyPad.gif", 100)
{
}

void LilyPad::Attacted(int hurt)
{
    if (protectedByPassenger) return;
    Plant::Attacted(hurt);
}

void LilyPad::plantAction()
{
}

LilyPad::~LilyPad()
{
}
