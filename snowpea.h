#ifndef SNOWPEA_H
#define SNOWPEA_H

#include "bullet.h"

class SnowPea : public Bullet
{
    Q_OBJECT
    bool isThawed = false;
public:
    explicit SnowPea(QString objPath,int power);

protected:
    void DealZombie(Zombie *zombie)override;
    void onPassTorchwood(Plant *tw)override;
};

#endif // SNOWPEA_H
