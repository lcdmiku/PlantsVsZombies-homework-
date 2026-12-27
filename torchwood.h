#ifndef TORCHWOOD_H
#define TORCHWOOD_H

#include "plant.h"

// 火炬树桩：普通豌豆穿过时点燃为双倍伤害的溅射火球；寒冰豌豆穿过时融化为普通豌豆
class Torchwood : public Plant
{
    Q_OBJECT

public:
    explicit Torchwood(QGraphicsObject *parent = nullptr);
    ~Torchwood() override;

protected:
    void plantAction() override;
};

#endif // TORCHWOOD_H
