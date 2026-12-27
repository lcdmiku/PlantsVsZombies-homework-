#include "spikeweed.h"
#include "gamescene.h"
#include "plantarea.h"
#include "zomboni.h"

Spikeweed::Spikeweed(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/Spikeweed/Spikeweed.gif", 100)
{
    setUneatable(); // 僵尸无法啃咬地刺，直接从上方踩过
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
                    // 原版机制：地刺扎爆冰车轮胎造成巨额伤害，同时地刺自身损毁
                    z->beHeated(1500, DieType::Normal);
                    playSoundEffect("qrc:/res/GameRes/audio/splat3.wav");
                    DealDead();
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
    Spikeweed::plantAction();
}

QRectF Spikeweed::boundingRect() const
{
    return QRectF(-43.0, -18.0 + DRAW_OFFSET_Y, 86.0, 36.0);
}

void Spikeweed::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    painter->save();
    painter->translate(0.0, DRAW_OFFSET_Y);
    Plant::paint(painter, option, widget);
    painter->restore();
}

void Spikeweed::plantAction()
{
    // 持续扎伤逻辑由 m_detectTimer 驱动
}

Spikeweed::~Spikeweed()
{
}
