#ifndef PUFFSHROOM_H
#define PUFFSHROOM_H

#include "plant.h"

// 小喷菇：0 阳光免费种植，短射程（约 3 格），黑夜前期主力防线
class PuffShroom : public Plant
{
    Q_OBJECT
    static constexpr qreal SHORT_RANGE_X = 260.0; // 约 3 格射程

public:
    explicit PuffShroom(QGraphicsObject *parent = nullptr);
    ~PuffShroom() override;

protected:
    void plantAction() override;
};

#endif // PUFFSHROOM_H
