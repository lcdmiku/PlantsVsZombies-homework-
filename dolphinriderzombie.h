#ifndef DOLPHINRIDERZOMBIE_H
#define DOLPHINRIDERZOMBIE_H

#include "zombie.h"

// 海豚骑士僵尸：骑着海豚在水路高速冲锋，遇到第一株水面植物时一跃而过（会被高坚果挡住）
class DolphinRiderZombie : public Zombie
{
    Q_OBJECT
    bool hasDolphin = true;
    bool isJumping = false;

public:
    explicit DolphinRiderZombie();
    ~DolphinRiderZombie() override;

protected:
    void Action(Plant *plant) override;
    void setCurrentGif() override;
};

#endif // DOLPHINRIDERZOMBIE_H
