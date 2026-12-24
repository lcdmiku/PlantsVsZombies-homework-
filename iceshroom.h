#ifndef ICESHROOM_H
#define ICESHROOM_H

#include "plant.h"

// 寒冰菇：75 阳光一次性全屏控场，短暂停顿后冻结草坪上所有僵尸 4 秒，随后减速 10 秒
class IceShroom : public Plant
{
    Q_OBJECT
public:
    explicit IceShroom(QGraphicsObject *parent = nullptr);
    ~IceShroom() override;

protected:
    void plantAction() override;
};

#endif // ICESHROOM_H
