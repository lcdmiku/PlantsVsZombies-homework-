#ifndef DUCKYTUBEZOMBIE_H
#define DUCKYTUBEZOMBIE_H

#include "zombie.h"

// 鸭子救生圈僵尸：泳池水路专属基础僵尸，套着小黄鸭泳圈在水面游进
class DuckyTubeZombie : public Zombie
{
    Q_OBJECT
public:
    explicit DuckyTubeZombie();
    ~DuckyTubeZombie() override;

protected:
    void Action(Plant *plant) override;
    void setCurrentGif() override;
};

#endif // DUCKYTUBEZOMBIE_H
