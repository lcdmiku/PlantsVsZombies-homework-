#include "sunshroom.h"
#include <QGraphicsScene>

SunShroom::SunShroom(QGraphicsObject *parent)
    : Plant(parent, ":/res/GameRes/images/Plants/SunShroom/SunShroom.gif", 80)
{
    m_detectTimer = new QTimer(this);
    m_detectTimer->setSingleShot(false);

    growTimer = new QTimer(this);
    growTimer->setSingleShot(true);
    connect(growTimer, &QTimer::timeout, this, &SunShroom::growNow);
    growTimer->start(GROW_DURATION_MS);

    SunShroom::plantAction();

    // 种下后 6 秒产出第一颗小阳光，随后每 15 秒稳定产出
    QTimer::singleShot(6000, this, [this]() {
        if (isDead) return;
        emit findZombie(nullptr);
        if (m_detectTimer && !m_detectTimer->isActive()) {
            m_detectTimer->start(SUN_INTERVAL_MS);
        }
    });
}

void SunShroom::growNow()
{
    if (isDead || grown) return;
    grown = true;
    growRemainingMs = 0;
    if (growTimer && growTimer->isActive()) growTimer->stop();
    CurrentGif = ":/res/GameRes/images/Plants/SunShroom/SunShroom2.gif";
    ToCurrentGif();
}

void SunShroom::plantAction()
{
    auto produceOne = [this]() {
        if (isDead || !scene()) return;
        const qreal x = QRandomGenerator::global()->generateDouble() * 14.0 - 7.0;
        const qreal y = QRandomGenerator::global()->generateDouble() * 10.0 + 14.0;
        const int val = grown ? 25 : 15;
        SunLight *sunlight = new SunLight(val);
        sunlight->setPos(mapToScene(QPointF(x, y)));
        emit sunlightProduce(sunlight);
        scene()->addItem(sunlight);
    };

    connect(this, &Plant::findZombie, this, [produceOne](MyObject*) { produceOne(); });
    connect(m_detectTimer, &QTimer::timeout, this, produceOne);
}

void SunShroom::GamePause()
{
    Plant::GamePause();
    if (growTimer && growTimer->isActive()) {
        growRemainingMs = qMax(100, growTimer->remainingTime());
        growTimer->stop();
    }
}

void SunShroom::GameContinue()
{
    Plant::GameContinue();
    if (growTimer && !grown && growRemainingMs > 0 && !isDead) {
        growTimer->start(growRemainingMs);
        growRemainingMs = 0;
    }
}

SunShroom::~SunShroom()
{
}
