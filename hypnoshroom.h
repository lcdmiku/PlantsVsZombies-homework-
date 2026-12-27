#ifndef HYPNOSHROOM_H
#define HYPNOSHROOM_H

#include "plant.h"

// 魅惑菇：被僵尸啃食后将其策反（染成粉紫色、掉头向右冲锋并自动啃杀敌方僵尸）
class HypnoShroom : public Plant
{
    Q_OBJECT

public:
    explicit HypnoShroom(QGraphicsObject *parent = nullptr);
    ~HypnoShroom() override;

    void onBittenBy(Zombie *zombie) override;

protected:
    void plantAction() override;
};

#endif // HYPNOSHROOM_H
