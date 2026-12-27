#include "spikerock.h"
#include "gamescene.h"
#include "plantarea.h"
#include "zomboni.h"

Spikerock::Spikerock(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/Spikerock/Spikerock.gif", 100)
{
    setUneatable();
    setZValue(1);

    m_detectTimer = new QTimer(this);
    connect(m_detectTimer, &QTimer::timeout, this, [this]() {
        if (isDead) return;
        if (attackCooldownMs > 0) {
            attackCooldownMs -= DETECT_TICK_MS;
            return;
        }
        GameScene *gs = getGameScene();
        if (!gs) return;

        auto *area = dynamic_cast<PlantArea*>(parentItem());
        const int myRow = area ? area->r() : gs->rowAtY(scenePos().y());
        const qreal myX = scenePos().x();

        bool hitAny = false;
        for (Zombie *z : gs->getZombies()) {
            if (!z || z->IsDead()) continue;
            if (gs->rowAtY(z->y() + ZOMBIE_ROW_OFFSET_Y) != myRow) continue;
            const qreal footX = z->x() + ZOMBIE_FOOT_OFFSET_X;
            if (qAbs(footX - myX) <= SPIKE_RADIUS_X) {
                if (dynamic_cast<Zomboni*>(z)) {
                    z->beHeated(1500, DieType::Normal);
                    playSoundEffect("qrc:/res/GameRes/audio/splat3.wav");
                    durability--;
                    if (durability <= 0) {
                        DealDead();
                        return;
                    }
                    setCurrentGif();
                    ToCurrentGif();
                    attackCooldownMs = static_cast<int>(SPIKE_INTERVAL_MS / bulletSpeedRate);
                    return;
                }
                z->beHeated(static_cast<int>(SPIKE_DAMAGE * bulletPowerRate), DieType::Normal);
                hitAny = true;
            }
        }
        if (hitAny) {
            playSoundEffect("qrc:/res/GameRes/audio/splat3.wav");
            attackCooldownMs = static_cast<int>(SPIKE_INTERVAL_MS / bulletSpeedRate);
        }
    });

    m_detectTimer->start(DETECT_TICK_MS);
    Spikerock::plantAction();
}

QRectF Spikerock::boundingRect() const
{
    return QRectF(-42.0, -22.0 + DRAW_OFFSET_Y, 84.0, 44.0);
}

void Spikerock::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->save();
    painter->translate(0.0, DRAW_OFFSET_Y);
    Plant::paint(painter, option, widget);
    painter->restore();
}

void Spikerock::setCurrentGif()
{
    if (durability <= 1) {
        CurrentGif = ":/res/GameRes/images/Plants/Spikerock/3.gif";
    } else if (durability == 2) {
        CurrentGif = ":/res/GameRes/images/Plants/Spikerock/2.gif";
    } else {
        CurrentGif = ":/res/GameRes/images/Plants/Spikerock/Spikerock.gif";
    }
}

void Spikerock::plantAction()
{
}

Spikerock::~Spikerock()
{
}
