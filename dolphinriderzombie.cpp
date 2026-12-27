#include "dolphinriderzombie.h"
#include "lilypad.h"
#include "tallnut.h"
#include <QPropertyAnimation>

DolphinRiderZombie::DolphinRiderZombie()
    : Zombie(":/res/GameRes/images/Zombies/DolphinRiderZombie/Walk2.gif",
             ZombieType::DolphinRiderZombie,
             ":/res/GameRes/images/Zombies/DolphinRiderZombie/Attack.gif",
             300, 55, 18)
{
}

void DolphinRiderZombie::setCurrentGif()
{
    if (isJumping) {
        CurrentGif = ":/res/GameRes/images/Zombies/DolphinRiderZombie/Jump2.gif";
        return;
    }
    if (!attackedPlant) {
        CurrentGif = hasDolphin
            ? ":/res/GameRes/images/Zombies/DolphinRiderZombie/Walk2.gif"
            : ":/res/GameRes/images/Zombies/DolphinRiderZombie/Walk3.gif";
    }
    Zombie::setCurrentGif();
}

void DolphinRiderZombie::Action(Plant *plant)
{
    if (!plant || plant->isWalkThrough() || isDead || isJumping || isDiverting || hypnotized) return;
    if (auto *lp = dynamic_cast<LilyPad*>(plant)) {
        if (lp->isProtected()) return;
    }

    if (hasDolphin) {
        // 原版机制：高坚果会挡住海豚骑士的跳跃，迫使其失去海豚并停下啃咬
        if (dynamic_cast<TallNut*>(plant)) {
            hasDolphin = false;
            speed = 24;
            Zombie::attack(plant);
            return;
        }

        // 跃过第一株水面植物
        hasDolphin = false;
        isJumping = true;
        stopMoving();
        playSoundEffect("qrc:/res/GameRes/audio/polevault.wav");
        CurrentGif = ":/res/GameRes/images/Zombies/DolphinRiderZombie/Jump2.gif";
        ToCurrentGif();

        auto *jumpAnim = new QPropertyAnimation(this, "pos", this);
        jumpAnim->setDuration(460);
        jumpAnim->setStartValue(pos());
        jumpAnim->setEndValue(QPointF(x() - 95.0, y()));
        jumpAnim->setEasingCurve(QEasingCurve::OutQuad);
        connect(jumpAnim, &QPropertyAnimation::finished, this, [this]() {
            isJumping = false;
            speed = 24;
            if (!isDead && !isFrozen && !hypnotized) {
                CurrentGif = ":/res/GameRes/images/Zombies/DolphinRiderZombie/Walk3.gif";
                ToCurrentGif();
                continueMoving();
            }
        });
        jumpAnim->start(QAbstractAnimation::DeleteWhenStopped);
        return;
    }

    Zombie::attack(plant);
}

DolphinRiderZombie::~DolphinRiderZombie()
{
}
