#include "twinsunflower.h"

TwinSunflower::TwinSunflower(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/TwinSunflower/TwinSunflower1.gif", 100),
      sunlightInterval(15000)
{
    m_detectTimer = new QTimer(this);
    m_detectTimer->setSingleShot(false);
    TwinSunflower::plantAction();

    // 种下后 6 秒产出第一对阳光，之后每 15 秒稳定产出两颗 25 阳光
    QTimer::singleShot(6000, this, [this]() {
        if (isDead) return;
        emit findZombie(nullptr);
        if (m_detectTimer && !m_detectTimer->isActive()) {
            m_detectTimer->start(sunlightInterval);
        }
    });
}

void TwinSunflower::plantAction()
{
    auto spawnSun = [this](qreal offsetX) {
        if (isDead || !scene()) return;
        const qreal jitterY = QRandomGenerator::global()->generateDouble() * 10.0 + 12.0;
        SunLight *sunlight = new SunLight(25);
        sunlight->setPos(mapToScene(QPointF(offsetX, jitterY)));
        emit sunlightProduce(sunlight);
        scene()->addItem(sunlight);
    };

    auto producePair = [this, spawnSun]() {
        if (isDead || !scene()) return;
        spawnSun(-18.0);
        QTimer::singleShot(200, this, [spawnSun]() {
            spawnSun(18.0);
        });
    };

    connect(this, &Plant::findZombie, this, [producePair](MyObject*) { producePair(); });
    connect(m_detectTimer, &QTimer::timeout, this, producePair);
}

TwinSunflower::~TwinSunflower()
{
}
