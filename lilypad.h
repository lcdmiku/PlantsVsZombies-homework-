#ifndef LILYPAD_H
#define LILYPAD_H

#include "plant.h"

// 睡莲：铺在泳池水面作为底座，允许在其上方种植普通陆地植物
class LilyPad : public Plant
{
    Q_OBJECT
    bool protectedByPassenger = false;

public:
    explicit LilyPad(QGraphicsObject *parent = nullptr);
    ~LilyPad() override;

    // 当上方承载有陆地植物时，僵尸优先啃食上方植物，睡莲暂不受伤
    void setProtected(bool on) { protectedByPassenger = on; }
    bool isProtected() const { return protectedByPassenger; }
    void Attacted(int hurt) override;

protected:
    void plantAction() override;
};

#endif // LILYPAD_H
