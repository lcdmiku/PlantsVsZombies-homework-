#ifndef GARLIC_H
#define GARLIC_H

#include "plant.h"

// 大蒜：僵尸啃咬一口后因难闻气味立刻被迫改道至相邻上下行，拥有三阶段破损外观
class Garlic : public Plant
{
    Q_OBJECT

public:
    explicit Garlic(QGraphicsObject *parent = nullptr);
    ~Garlic() override;

    void onBittenBy(Zombie *zombie) override;

protected:
    void plantAction() override;
    void setCurrentGif() override;
};

#endif // GARLIC_H
