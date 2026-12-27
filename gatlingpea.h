#ifndef GATLINGPEA_H
#define GATLINGPEA_H

#include "plant.h"

// 机枪射手：每次向本行前方连射 4 颗豌豆，配合火炬树桩可倾泻四连溅射火球
class GatlingPea : public Plant
{
    Q_OBJECT

public:
    explicit GatlingPea(QGraphicsObject *parent = nullptr);
    ~GatlingPea() override;

protected:
    void plantAction() override;

private:
    void firePea();
};

#endif // GATLINGPEA_H
