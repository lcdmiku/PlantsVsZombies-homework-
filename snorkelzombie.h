#ifndef SNORKELZOMBIE_H
#define SNORKELZOMBIE_H

#include "zombie.h"

// 潜水僵尸：水下潜行时免疫普通直线子弹，靠近啃咬水面植物时浮出水面
class SnorkelZombie : public Zombie
{
    Q_OBJECT
public:
    explicit SnorkelZombie();
    ~SnorkelZombie() override;

    bool isSubmerged() const override { return !isDead && !attackedPlant && !hypnotized; }

protected:
    void Action(Plant *plant) override;
    void setCurrentGif() override;
};

#endif // SNORKELZOMBIE_H
