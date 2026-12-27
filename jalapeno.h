#ifndef JALAPENO_H
#define JALAPENO_H

#include "plant.h"

// 火爆辣椒：短暂蓄力后释放贯穿整行的烈焰，瞬间烧毁同一行所有僵尸
class Jalapeno : public Plant
{
    Q_OBJECT
    static constexpr int FUSE_DURATION_MS = 720;
    static constexpr int FLAME_DAMAGE = 1800;

public:
    explicit Jalapeno(QGraphicsObject *parent = nullptr);
    ~Jalapeno() override;

protected:
    void plantAction() override;
};

#endif // JALAPENO_H
